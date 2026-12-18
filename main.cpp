#include <cassert>
#include <cstdlib>
#include <ctime>
#include "randombinarytree.hpp"

int main() {
    std::srand(std::time(nullptr));

    RandomBinaryTree<int> tree;

    assert(tree.empty());
    assert(tree.calc_leaves() == 0);
    assert(tree.calc_leaves_iter() == 0);

    tree.insert(10);
    assert(!tree.empty());
    assert(tree.top() == 10);
    assert(tree.calc_leaves() == 1);
    assert(tree.calc_leaves_iter() == 1);

    tree.insert(20);
    assert(tree.calc_leaves() == 1);
    assert(tree.calc_leaves_iter() == 1);

    tree.insert(30);
    tree.insert(40);
    tree.insert(50);
    tree.insert(60);
    tree.insert(70);

    assert(tree.search(40) != nullptr && *tree.search(40) == 40);
    assert(tree.search(99) == nullptr);
    assert(tree.calc_leaves() >= 1);
    assert(tree.calc_leaves() == tree.calc_leaves_iter());

    tree.clear();
    assert(tree.empty());
    assert(tree.calc_leaves() == 0);
    assert(tree.calc_leaves_iter() == 0);

    BSTNode<int> *manualRoot = new BSTNode<int>(1);
    manualRoot->left = new BSTNode<int>(2);
    manualRoot->right = new BSTNode<int>(3);
    manualRoot->left->left = new BSTNode<int>(4);
    manualRoot->left->right = new BSTNode<int>(5);
    assert(tree.calc_leaves(manualRoot) == 3);
    assert(tree.calc_leaves_iter(manualRoot) == 3);
    delete manualRoot;

    BSTNode<int> *lineRoot = new BSTNode<int>(1);
    lineRoot->right = new BSTNode<int>(2);
    lineRoot->right->right = new BSTNode<int>(3);
    assert(tree.calc_leaves(lineRoot) == 1);
    assert(tree.calc_leaves_iter(lineRoot) == 1);
    delete lineRoot;

    return 0;
}