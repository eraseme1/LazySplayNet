#include "../SplayTree/splay_tree.h"
#include <gtest/gtest.h>
#include <set>
#include <vector>
#include <random>
#include <algorithm>
#include <climits>

namespace {

    int CheckInvariantsAndCollect(Node *x, Node *expected_parent,
                               int lo, int hi, std::vector<int> &out) {
    if (!x) return 0;

    EXPECT_EQ(x->parent, expected_parent)
        << "Node " << x->val << " has a parent pointer that does not "
        << "match its actual parent in the tree.";
    EXPECT_GE(x->val, lo) << "BST property violated at node " << x->val;
    EXPECT_LE(x->val, hi) << "BST property violated at node " << x->val;

    int count = 1;
    count += CheckInvariantsAndCollect(x->left_child, x, lo, x->val - 1, out);
    out.push_back(x->val);
    count += CheckInvariantsAndCollect(x->right_child, x, x->val + 1, hi, out);
    return count;
}

void ExpectValidTree(SplayTree &t, const std::set<int> &expected) {
    std::vector<int> inorder;
    int count = CheckInvariantsAndCollect(t.root, nullptr, INT_MIN, INT_MAX, inorder);
    EXPECT_EQ(count, static_cast<int>(expected.size()));
    std::vector<int> expected_vec(expected.begin(), expected.end());
    EXPECT_EQ(inorder, expected_vec);
}

}  // namespace

TEST(SplayTreeBasics, DefaultConstructedTreeIsEmpty) {
    SplayTree t;
    EXPECT_EQ(t.root, nullptr);
}

TEST(SplayTreeBasics, InsertSingleElementBecomesRoot) {
    SplayTree t;
    t.insert(42);
    ASSERT_NE(t.root, nullptr);
    EXPECT_EQ(t.root->val, 42);
    EXPECT_EQ(t.root->parent, nullptr);
}

TEST(SplayTreeBasics, InsertMaintainsBstProperty) {
    SplayTree t;
    std::set<int> expected;
    for (int v : {50, 20, 70, 10, 30, 60, 80, 5, 15}) {
        t.insert(v);
        expected.insert(v);
        ExpectValidTree(t, expected);
    }
}

TEST(SplayTreeBasics, InsertDuplicateDoesNotCreateExtraNode) {
    SplayTree t;
    for (int v : {1, 2, 3, 4}) t.insert(v);
    t.insert(2);
    std::set<int> expected = {1, 2, 3, 4};
    ExpectValidTree(t, expected);
    EXPECT_EQ(t.root->val, 2);
}

TEST(SplayTreeSearch, FoundElementIsSplayedToRoot) {
    SplayTree t;
    for (int v : {50, 20, 70, 10, 30, 60, 80}) t.insert(v);

    Node *found = t.search(10);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->val, 10);
    EXPECT_EQ(t.root, found);
    EXPECT_EQ(t.root->parent, nullptr);

    std::set<int> expected = {50, 20, 70, 10, 30, 60, 80};
    ExpectValidTree(t, expected);
}

TEST(SplayTreeSearch, MissingElementReturnsNullButSplaysLastVisited) {
    SplayTree t;
    for (int v : {50, 20, 70}) t.insert(v);

    Node *found = t.search(21);
    EXPECT_EQ(found, nullptr);
    ASSERT_NE(t.root, nullptr);
    EXPECT_EQ(t.root->val, 20);

    std::set<int> expected = {50, 20, 70};
    ExpectValidTree(t, expected);
}

TEST(SplayTreeSearch, SearchOnEmptyTreeReturnsNull) {
    SplayTree t;
    EXPECT_EQ(t.search(1), nullptr);
    EXPECT_EQ(t.root, nullptr);
}

TEST(SplayTreePeek, DoesNotModifyTreeStructure) {
    SplayTree t;
    for (int v : {50, 20, 70, 10, 30}) t.insert(v);
    Node *root_before = t.root;

    Node *found = t.peek(10);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->val, 10);
    EXPECT_EQ(t.root, root_before) << "peek() must not restructure the tree";
}

TEST(SplayTreePeek, ReturnsNullForMissingValue) {
    SplayTree t;
    for (int v : {50, 20, 70}) t.insert(v);
    EXPECT_EQ(t.peek(999), nullptr);
}

TEST(SplayTreeRemove, RemoveLeaf) {
    SplayTree t;
    for (int v : {50, 20, 70, 10}) t.insert(v);
    t.remove(10);
    std::set<int> expected = {50, 20, 70};
    ExpectValidTree(t, expected);
    EXPECT_EQ(t.peek(10), nullptr);
}

TEST(SplayTreeRemove, RemoveNodeWithOneChild) {
    SplayTree t;
    for (int v : {50, 20, 70, 10}) t.insert(v);
    t.remove(20);
    std::set<int> expected = {50, 70, 10};
    ExpectValidTree(t, expected);
    EXPECT_EQ(t.peek(20), nullptr);
}

TEST(SplayTreeRemove, RemoveNodeWithTwoChildren) {
    SplayTree t;
    for (int v : {50, 20, 70, 10, 30}) t.insert(v);
    t.remove(20);
    std::set<int> expected = {50, 70, 10, 30};
    ExpectValidTree(t, expected);
    EXPECT_EQ(t.peek(20), nullptr);
}

TEST(SplayTreeRemove, RemoveRootRepeatedlyEmptiesTree) {
    SplayTree t;
    std::set<int> expected;
    for (int v : {5, 3, 8, 1, 4, 7, 9}) {
        t.insert(v);
        expected.insert(v);
    }
    while (!expected.empty()) {
        int v = t.root->val;
        t.remove(v);
        expected.erase(v);
        ExpectValidTree(t, expected);
    }
    EXPECT_EQ(t.root, nullptr);
}

TEST(SplayTreeRemove, RemoveMissingValueIsNoOp) {
    SplayTree t;
    std::set<int> expected;
    for (int v : {5, 3, 8}) {
        t.insert(v);
        expected.insert(v);
    }
    t.remove(999);
    ExpectValidTree(t, expected);
}

TEST(SplayTreeRemove, RemoveFromEmptyTreeIsSafe) {
    SplayTree t;
    EXPECT_NO_FATAL_FAILURE(t.remove(1));
    EXPECT_EQ(t.root, nullptr);
}

TEST(SplayTreeCopy, CopyConstructorProducesIndependentDeepCopy) {
    SplayTree original;
    for (int v : {50, 20, 70, 10, 30}) original.insert(v);

    SplayTree copy(original);
    std::set<int> expected = {50, 20, 70, 10, 30};
    ExpectValidTree(copy, expected);

    ASSERT_NE(copy.root, original.root) << "copy must own distinct nodes";

    copy.insert(999);
    EXPECT_EQ(original.peek(999), nullptr);
    EXPECT_NE(copy.peek(999), nullptr);
}

TEST(SplayTreeCopy, CopyAssignmentProducesIndependentDeepCopy) {
    SplayTree original;
    for (int v : {50, 20, 70}) original.insert(v);

    SplayTree other;
    other.insert(1);
    other = original;

    std::set<int> expected = {50, 20, 70};
    ExpectValidTree(other, expected);
    ASSERT_NE(other.root, original.root);

    other.remove(20);
    EXPECT_NE(original.peek(20), nullptr) << "original must be unaffected";
}

TEST(SplayTreeCopy, SelfAssignmentIsSafe) {
    SplayTree t;
    for (int v : {3, 1, 2}) t.insert(v);
    t = t;
    std::set<int> expected = {1, 2, 3};
    ExpectValidTree(t, expected);
}

TEST(SplayTreeCopy, CopyOfEmptyTreeIsEmpty) {
    SplayTree empty;
    SplayTree copy(empty);
    EXPECT_EQ(copy.root, nullptr);
}

TEST(SplayTreeMove, MoveConstructorTransfersOwnership) {
    SplayTree original;
    for (int v : {50, 20, 70}) original.insert(v);
    Node *root_before = original.root;

    SplayTree moved(std::move(original));
    EXPECT_EQ(moved.root, root_before);
    EXPECT_EQ(original.root, nullptr) << "moved-from tree should be empty";

    std::set<int> expected = {50, 20, 70};
    ExpectValidTree(moved, expected);
}

TEST(SplayTreeMove, MoveAssignmentTransfersOwnership) {
    SplayTree original;
    for (int v : {50, 20, 70}) original.insert(v);
    Node *root_before = original.root;

    SplayTree other;
    other.insert(1);
    other = std::move(original);

    EXPECT_EQ(other.root, root_before);
    EXPECT_EQ(original.root, nullptr);

    std::set<int> expected = {50, 20, 70};
    ExpectValidTree(other, expected);
}

TEST(SplayTreeMove, SelfMoveAssignmentIsSafe) {
    SplayTree t;
    for (int v : {3, 1, 2}) t.insert(v);
    t = std::move(t);
    std::set<int> expected = {1, 2, 3};
    ExpectValidTree(t, expected);
}

TEST(SplayTreeConstruction, ConstructFromNodePointerBecomesOwnedRoot) {
    Node *n = new Node(5);
    n->left_child = new Node(3);
    n->left_child->parent = n;

    SplayTree t(n);
    EXPECT_EQ(t.root, n);
    EXPECT_EQ(t.root->parent, nullptr);

    std::set<int> expected = {3, 5};
    ExpectValidTree(t, expected);
}

TEST(SplayTreeStress, RandomOperationsMatchReferenceSet) {
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> value_dist(0, 200);
    std::uniform_int_distribution<int> op_dist(0, 2);

    SplayTree t;
    std::set<int> reference;

    for (int iter = 0; iter < 3000; ++iter) {
        int v = value_dist(rng);
        int op = op_dist(rng);

        if (op == 0) {
            t.insert(v);
            reference.insert(v);
        } else if (op == 1) {
            t.remove(v);
            reference.erase(v);
        } else {
            Node *found = t.search(v);
            bool should_exist = reference.count(v) > 0;
            EXPECT_EQ(found != nullptr, should_exist);
        }

        ExpectValidTree(t, reference);
        if (::testing::Test::HasFatalFailure()) break;
    }
}

TEST(SplayTreeStress, CopyDuringRandomOperationsStaysIndependent) {
    std::mt19937 rng(999);
    std::uniform_int_distribution<int> value_dist(0, 50);

    SplayTree t;
    std::set<int> reference;
    for (int i = 0; i < 30; ++i) {
        int v = value_dist(rng);
        t.insert(v);
        reference.insert(v);
    }

    SplayTree snapshot(t);
    std::set<int> snapshot_reference = reference;

    for (int i = 0; i < 30; ++i) {
        int v = value_dist(rng);
        t.remove(v);
        reference.erase(v);
    }

    ExpectValidTree(snapshot, snapshot_reference);
    ExpectValidTree(t, reference);
}
