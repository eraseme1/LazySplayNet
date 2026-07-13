#include "lazy_splaynet.h"
#include "../SplayTree/utils.h"

LazySplayNet::LazySplayNet(int alpha)
    : alpha(alpha), curr_cost(0), epoch_number(0) {
}

void LazySplayNet::add(int x) {
    logical.insert(x);
    physical.insert(x);
}

int LazySplayNet::comm(int u, int v) {
    Node *pu = physical.peek(u);
    Node *pv = physical.peek(v);
    if (!pu || !pv) {
        return -1;
    }
 
    int cost = dist(pu, pv);
 
    Node *lu = logical.peek(u);
    Node *lv = logical.peek(v);
    if (lu) {
        logical.splay(lu);
    }
    if (lv) {
        logical.splay(lv);
    }
    curr_cost += cost;
 
    if (curr_cost >= alpha) {
        sync();
    }
 
    return cost;
}
void LazySplayNet::sync() {
    physical = logical;
    curr_cost = 0;
    epoch_number++;
}