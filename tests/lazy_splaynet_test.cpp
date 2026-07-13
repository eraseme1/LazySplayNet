#include "../Lazy/lazy_splaynet.h"
#include "../SplayTree/splay_tree.h"
#include "../SplayTree/utils.h"
#include <gtest/gtest.h>
#include <random>
#include <vector>

TEST(LazySplayNetBasics, InitialStateIsZeroed) {
    LazySplayNet net(10);
    EXPECT_EQ(net.alpha_value(), 10);
    EXPECT_EQ(net.epoch(), 0);
    EXPECT_EQ(net.epoch_cost(), 0);
}

TEST(LazySplayNetBasics, CommOnUnknownNodeReturnsMinusOne) {
    LazySplayNet net(100);
    net.add(1);
    EXPECT_EQ(net.comm(1, 2), -1);
    EXPECT_EQ(net.comm(2, 1), -1);
    EXPECT_EQ(net.comm(5, 6), -1);
}

TEST(LazySplayNetBasics, SelfCommunicationCostsZero) {
    LazySplayNet net(100);
    net.add(1);
    net.add(2);
    net.add(3);
    EXPECT_EQ(net.comm(2, 2), 0);
}

TEST(LazySplayNetTwoNodes, CostIsOneAndSyncsEveryFifthCall) {
    LazySplayNet net(5);
    net.add(1);
    net.add(2);

    for (int call = 1; call <= 15; ++call) {
        EXPECT_EQ(net.comm(1, 2), 1) << "call #" << call;
        EXPECT_EQ(net.epoch_cost(), call % 5) << "call #" << call;
        EXPECT_EQ(net.epoch(), call / 5) << "call #" << call;
    }
}

TEST(LazySplayNetTwoNodes, SwappedArgumentOrderGivesSameCost) {
    LazySplayNet net(100);
    net.add(1);
    net.add(2);
    EXPECT_EQ(net.comm(1, 2), net.comm(2, 1));
}

TEST(LazySplayNetTwoNodes, NoSyncBelowThreshold) {
    LazySplayNet net(1000);
    net.add(1);
    net.add(2);
    for (int i = 1; i <= 50; ++i) {
        net.comm(1, 2);
    }
    EXPECT_EQ(net.epoch(), 0);
    EXPECT_EQ(net.epoch_cost(), 50);
}

TEST(LazySplayNetThreeNodes, KnownChainDistances) {
    LazySplayNet net(1000);
    net.add(1);
    net.add(2);
    net.add(3);

    EXPECT_EQ(net.comm(1, 3), 2);
    EXPECT_EQ(net.comm(1, 2), 1);
    EXPECT_EQ(net.comm(2, 3), 1);
}

TEST(LazySplayNetRegression, FixedTrafficScenario) {
    LazySplayNet net(10);
    for (int i = 1; i <= 7; i++) net.add(i);

    std::vector<std::pair<int, int>> requests = {
        {1, 7}, {2, 6}, {1, 7}, {3, 5},
        {1, 7}, {2, 6}, {4, 4}, {1, 7},
    };
    std::vector<int> expected_costs  = {6, 4, 3, 2, 3, 1, 0, 3};
    std::vector<int> expected_epochs = {0, 1, 1, 1, 1, 1, 1, 2};

    for (size_t i = 0; i < requests.size(); ++i) {
        int cost = net.comm(requests[i].first, requests[i].second);
        EXPECT_EQ(cost, expected_costs[i]) << "at request #" << i;
        EXPECT_EQ(net.epoch(), expected_epochs[i]) << "at request #" << i;
    }
}

namespace {

class ShadowLazySplayNet {
public:
    explicit ShadowLazySplayNet(int alpha) : alpha_(alpha) {}

    void add(int x) {
        logical_.insert(x);
        physical_.insert(x);
    }

    int comm(int u, int v) {
        Node *pu = physical_.peek(u);
        Node *pv = physical_.peek(v);
        if (!pu || !pv) return -1;

        int cost = dist(pu, pv);

        Node *lu = logical_.peek(u);
        Node *lv = logical_.peek(v);
        if (lu) logical_.splay(lu);
        if (lv) logical_.splay(lv);

        curr_cost_ += cost;
        if (curr_cost_ >= alpha_) {
            physical_ = logical_;
            curr_cost_ = 0;
            epoch_++;
        }
        return cost;
    }

    int epoch() const { return epoch_; }
    int epoch_cost() const { return curr_cost_; }

private:
    SplayTree logical_, physical_;
    int alpha_;
    int curr_cost_ = 0;
    int epoch_ = 0;
};

}  // namespace

TEST(ShadowLazySplayNetTest, MatchesRealImplementationOnFixedScenario) {
    LazySplayNet real(10);
    ShadowLazySplayNet shadow(10);
    for (int i = 1; i <= 7; i++) {
        real.add(i);
        shadow.add(i);
    }

    std::vector<std::pair<int, int>> requests = {
        {1, 7}, {2, 6}, {1, 7}, {3, 5},
        {1, 7}, {2, 6}, {4, 4}, {1, 7},
    };

    for (auto [u, v] : requests) {
        EXPECT_EQ(real.comm(u, v), shadow.comm(u, v));
        EXPECT_EQ(real.epoch(), shadow.epoch());
        EXPECT_EQ(real.epoch_cost(), shadow.epoch_cost());
    }
}

TEST(ShadowLazySplayNetTest, MatchesRealImplementationOnRandomTraffic) {
    std::mt19937 rng(42);

    const int kNumNodes = 25;
    const int kAlpha = 30;

    LazySplayNet real(kAlpha);
    ShadowLazySplayNet shadow(kAlpha);

    for (int i = 1; i <= kNumNodes; ++i) {
        real.add(i);
        shadow.add(i);
    }

    std::uniform_int_distribution<int> node_dist(1, kNumNodes);
    for (int iter = 0; iter < 2000; ++iter) {
        int u = node_dist(rng);
        int v = node_dist(rng);

        int real_cost = real.comm(u, v);
        int shadow_cost = shadow.comm(u, v);
        ASSERT_EQ(real_cost, shadow_cost) << "mismatch at iter " << iter
                                           << " comm(" << u << ", " << v << ")";
        ASSERT_EQ(real.epoch(), shadow.epoch()) << "epoch mismatch at iter " << iter;
        ASSERT_EQ(real.epoch_cost(), shadow.epoch_cost())
            << "epoch_cost mismatch at iter " << iter;
    }
}
