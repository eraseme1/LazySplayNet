#include "splay_tree.h"
#include <utility>

SplayTree::SplayTree() : root(nullptr) {
}

SplayTree::SplayTree(Node *x) : root(x) {
    if (root) {
        root->parent = nullptr;
    }
}

SplayTree::SplayTree(const SplayTree &other) : root(nullptr) {
    root = clone(other.root, nullptr);
}

SplayTree &SplayTree::operator=(const SplayTree &other) {
    if (this == &other) {
        return *this;
    }
    clear(root);
    root = clone(other.root, nullptr);
    return *this;
}

Node *SplayTree::clone(Node *x, Node *parent){
    if (!x) {
        return nullptr;
    }
    Node *copy = new Node(x->val);
    copy->parent = parent;
    copy->left_child = clone(x->left_child, copy);
    copy->right_child = clone(x->right_child, copy);
    return copy;
}

SplayTree::SplayTree(SplayTree &&other) noexcept : root(other.root) {
    other.root = nullptr;
}

SplayTree &SplayTree::operator=(SplayTree &&other) noexcept {
    if (this == &other) {
        return *this;
    }
    clear(root);
    root = other.root;
    other.root = nullptr;
    return *this;
}

SplayTree::~SplayTree() {
    clear(root);
    root = nullptr;
}

void SplayTree::clear(Node *x) {
    if (!x) {
        return;
    }
    clear(x->left_child);
    clear(x->right_child);
    delete x;
}

void SplayTree::rotate(Node *x) {
    Node *p = x->parent;
    Node *g = p->parent;
 
    if (p->left_child == x) {
        p->left_child = x->right_child;
        if (x->right_child) x->right_child->parent = p;
        x->right_child = p;
    } else {
        p->right_child = x->left_child;
        if (x->left_child) x->left_child->parent = p;
        x->left_child = p;
    }
 
    p->parent = x;
    x->parent = g;
 
    if (g) {
        if (g->left_child == p) g->left_child = x;
        else g->right_child = x;
    }
}

void SplayTree::zig(Node *x) {
    rotate(x);
}
 
void SplayTree::zig_zig(Node *x) {
    rotate(x->parent);
    rotate(x);
}
 
void SplayTree::zig_zag(Node *x) {
    rotate(x);
    rotate(x);
}

void SplayTree::splay(Node *x) {
    if (!x) {
        return;
    }
 
    while (x->parent != nullptr) {
        Node *p = x->parent;
        Node *g = p->parent;
 
        if (g == nullptr) {
            zig(x);
        } else if ((g->left_child == p) == (p->left_child == x)) {
            zig_zig(x);
        } else {
            zig_zag(x);
        }
    }
 
    root = x;
}

Node *SplayTree::search(int x) {
    Node *cur = root;
    Node *last = nullptr;
 
    while (cur) {
        last = cur;
        if (cur->val == x) {
            splay(cur);
            return cur;
        } else if (x < cur->val) {
            cur = cur->left_child;
        } else {
            cur = cur->right_child;
        }
    }
 
    if (last) {
        splay(last);
    }
    return nullptr;
}

Node *SplayTree::peek(int val) {
    Node *cur = root;
    while (cur) {
        if (cur->val == val) {
            return cur;
        }

        cur = (val < cur->val) ? cur->left_child : cur->right_child;
    }
    return nullptr;
}

void SplayTree::insert(int x) {
    if (!root) {
        root = new Node(x);
        return;
    }
 
    Node *cur = root;
    Node *parent = nullptr;
 
    while (cur) {
        parent = cur;
        if (x == cur->val) {
            splay(cur);
            return;
        } else if (x < cur->val) {
            cur = cur->left_child;
        } else {
            cur = cur->right_child;
        }
    }
 
    Node *node = new Node(x);
    node->parent = parent;
    if (x < parent->val) {
        parent->left_child = node;
    } else {
        parent->right_child = node;
    }
 
    splay(node);
}

void SplayTree::remove(int x) {
    Node *node = search(x);
    if (!node) {
        return;
    }
 
    Node *l = node->left_child;
    Node *r = node->right_child;
    if (l) {
        l->parent = nullptr;
    }
    if (r) {
        r->parent = nullptr;
    }
 
    delete node;
    root = nullptr;

    if (!l) {
        root = r;
    } else if (!r) {
        root = l;
    } else {
        Node *cur = l;
        while (cur->right_child) {
            cur = cur->right_child;
        }
 
        SplayTree tmp(l);
        tmp.splay(cur);
        tmp.root->right_child = r;
        r->parent = tmp.root;
 
        *this = std::move(tmp);
    }
}