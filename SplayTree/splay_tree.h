#pragma once

struct Node {
    int val;
    Node *parent, *left_child, *right_child;

    Node(int v) {
        this->val = v;
        this->parent = nullptr;
        this->left_child = nullptr;
        this->right_child = nullptr;
    }
};

class SplayTree {
public:
    Node *root;

    void splay(Node *x);

    SplayTree();
    SplayTree(Node *x);
    SplayTree(const SplayTree &other);
    SplayTree &operator=(const SplayTree &other);
    SplayTree(SplayTree &&other) noexcept;
    SplayTree &operator=(SplayTree &&other) noexcept;

    Node *search(int x);
    Node *peek(int val);
    void insert(int x);
    void remove(int x);
    ~SplayTree();

private:
    void rotate(Node *x);
    void clear(Node *x);
    Node *clone(Node *x, Node *parent);
    void zig(Node *x);
    void zig_zig(Node *x);
    void zig_zag(Node *x);
};