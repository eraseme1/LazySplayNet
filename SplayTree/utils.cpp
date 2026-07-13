#include "utils.h"

int depth(Node *x) {
    int d = 0;
    while (x && x->parent) {
        x = x->parent;
        d++;
    }
    return d;
}

Node *lca(Node *a, Node *b) {
    if (!a || !b) {
        return nullptr;
    }
 
    int da = depth(a);
    int db = depth(b);
 
    while (da > db) {
        a = a->parent;
        da--;
    }
    while (db > da) {
        b = b->parent;
        db--;
    }
 
    while (a != b) {
        a = a->parent;
        b = b->parent;
    }
 
    return a;
}

int dist(Node *a, Node *b) {
    Node *l = lca(a, b);
    if (!l) {
        return -1;
    }
    return depth(a) + depth(b) - 2 * depth(l);
}
