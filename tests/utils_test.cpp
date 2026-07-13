#include "../SplayTree/utils.h"
#include <gtest/gtest.h>
#include <vector>

namespace {

struct NodeArena {
    std::vector<Node *> nodes;

    Node *make(int v) {
        Node *n = new Node(v);
        nodes.push_back(n);
        return n;
    }

    void link(Node *parent, Node *left, Node *right) {
        if (left) {
            parent->left_child = left;
            left->parent = parent;
        }
        if (right) {
            parent->right_child = right;
            right->parent = parent;
        }
    }

    ~NodeArena() {
        for (Node *n : nodes) delete n;
    }
};

}  // namespace

TEST(Depth, RootHasDepthZero) {
    NodeArena a;
    Node *root = a.make(1);
    EXPECT_EQ(depth(root), 0);
}

TEST(Depth, NullNodeHasDepthZero) {
    EXPECT_EQ(depth(nullptr), 0);
}

TEST(Depth, LinearChainDepthsAreCorrect) {
    NodeArena a;
    Node *n1 = a.make(1);
    Node *n2 = a.make(2);
    Node *n3 = a.make(3);
    Node *n4 = a.make(4);
    a.link(n1, n2, nullptr);
    a.link(n2, nullptr, n3);
    a.link(n3, n4, nullptr);

    EXPECT_EQ(depth(n1), 0);
    EXPECT_EQ(depth(n2), 1);
    EXPECT_EQ(depth(n3), 2);
    EXPECT_EQ(depth(n4), 3);
}

TEST(Depth, BalancedTreeDepths) {
    NodeArena a;
    Node *n4 = a.make(4), *n2 = a.make(2), *n6 = a.make(6);
    Node *n1 = a.make(1), *n3 = a.make(3), *n5 = a.make(5), *n7 = a.make(7);
    a.link(n4, n2, n6);
    a.link(n2, n1, n3);
    a.link(n6, n5, n7);

    EXPECT_EQ(depth(n4), 0);
    EXPECT_EQ(depth(n2), 1);
    EXPECT_EQ(depth(n6), 1);
    EXPECT_EQ(depth(n1), 2);
    EXPECT_EQ(depth(n3), 2);
    EXPECT_EQ(depth(n5), 2);
    EXPECT_EQ(depth(n7), 2);
}

TEST(Lca, NullptrInputReturnsNull) {
    NodeArena a;
    Node *n1 = a.make(1);
    EXPECT_EQ(lca(nullptr, n1), nullptr);
    EXPECT_EQ(lca(n1, nullptr), nullptr);
    EXPECT_EQ(lca(nullptr, nullptr), nullptr);
}

TEST(Lca, NodeWithItselfIsItself) {
    NodeArena a;
    Node *n1 = a.make(1);
    EXPECT_EQ(lca(n1, n1), n1);
}

TEST(Lca, ParentAndChild) {
    NodeArena a;
    Node *root = a.make(1);
    Node *child = a.make(2);
    a.link(root, child, nullptr);
    EXPECT_EQ(lca(root, child), root);
    EXPECT_EQ(lca(child, root), root);
}

TEST(Lca, BalancedTreeCommonAncestors) {
    NodeArena a;
    Node *n4 = a.make(4), *n2 = a.make(2), *n6 = a.make(6);
    Node *n1 = a.make(1), *n3 = a.make(3), *n5 = a.make(5), *n7 = a.make(7);
    a.link(n4, n2, n6);
    a.link(n2, n1, n3);
    a.link(n6, n5, n7);

    EXPECT_EQ(lca(n1, n3), n2);
    EXPECT_EQ(lca(n1, n7), n4);
    EXPECT_EQ(lca(n5, n7), n6);
    EXPECT_EQ(lca(n2, n6), n4);
    EXPECT_EQ(lca(n1, n4), n4);
}

TEST(Lca, UnbalancedDepthsStillFindCorrectAncestor) {
    NodeArena a;
    Node *n1 = a.make(1), *n2 = a.make(2), *n3 = a.make(3);
    Node *n4 = a.make(4), *n5 = a.make(5), *n6 = a.make(6);
    a.link(n1, nullptr, n2);
    a.link(n2, n3, n4);
    a.link(n3, n5, nullptr);
    a.link(n5, n6, nullptr);

    EXPECT_EQ(lca(n6, n4), n2);
    EXPECT_EQ(lca(n6, n3), n3);
    EXPECT_EQ(lca(n6, n1), n1);
}

TEST(Dist, NullInputReturnsMinusOne) {
    NodeArena a;
    Node *n1 = a.make(1);
    EXPECT_EQ(dist(nullptr, n1), -1);
    EXPECT_EQ(dist(n1, nullptr), -1);
}

TEST(Dist, DistanceToSelfIsZero) {
    NodeArena a;
    Node *n1 = a.make(1);
    EXPECT_EQ(dist(n1, n1), 0);
}

TEST(Dist, BalancedTreeDistances) {
    NodeArena a;
    Node *n4 = a.make(4), *n2 = a.make(2), *n6 = a.make(6);
    Node *n1 = a.make(1), *n3 = a.make(3), *n5 = a.make(5), *n7 = a.make(7);
    a.link(n4, n2, n6);
    a.link(n2, n1, n3);
    a.link(n6, n5, n7);

    EXPECT_EQ(dist(n1, n3), 2);
    EXPECT_EQ(dist(n1, n7), 4);
    EXPECT_EQ(dist(n2, n6), 2);
    EXPECT_EQ(dist(n4, n1), 2);
    EXPECT_EQ(dist(n1, n2), 1);
}
