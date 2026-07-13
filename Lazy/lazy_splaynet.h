#pragma once
#include "../SplayTree/splay_tree.h"

class LazySplayNet {
public:
    explicit LazySplayNet(int alpha);
    ~LazySplayNet() {
    }

    void add(int x);
    int comm(int u, int v);

    int epoch() {
        return epoch_number;
    }
    int epoch_cost() {
        return curr_cost;
    }
    int alpha_value() {
        return alpha;
    }

private:
    SplayTree logical, physical;
    int alpha, curr_cost, epoch_number;

    void sync();
};