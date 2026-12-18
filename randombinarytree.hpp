#ifndef RANDOMBINARYTREE_HPP
#define RANDOMBINARYTREE_HPP

#include <iostream>
#include <cassert>
#include <cstdlib>
#include <queue>
#include <stack>
#include <string>

template <typename T>
struct BSTNode {
    T value;
    BSTNode *left, *right;
    BSTNode() : value(T()), left(nullptr), right(nullptr) {}
    BSTNode(const T& item) : value(item), left(nullptr), right(nullptr) {}
    ~BSTNode() { delete left; delete right; }
};

template <typename T>
class RandomBinaryTree {
    BSTNode<T> *root;
public:
    RandomBinaryTree() : root(nullptr) {}
    virtual ~RandomBinaryTree() { delete root; }

    void clear() { delete root; root = nullptr; }
    bool empty() const { return root == nullptr; }
    T& top() { assert(root != nullptr); return root->value; }
    void insert(const T& item) { root = insert(root, item); }

    T* search(const T& item) const {
        auto ptr = search(root, item);
        return ((ptr == nullptr) ? nullptr : &(ptr->value));
    }

    int calc_leaves() const { return calc_leaves(root); }
    int calc_leaves_iter() const { return calc_leaves_iter(root); }

    void preorder() { preorder(root); }
    void inorder() { inorder(root); }
    void postorder() { postorder(root); }
    void preorder_iter();
    void bfs();
    void display() { display(root, 0); }

    BSTNode<T>* insert(BSTNode<T> *node, const T& item);
    BSTNode<T>* search(BSTNode<T> *node, const T& item) const;
    int calc_leaves(BSTNode<T> *node) const;
    int calc_leaves_iter(BSTNode<T> *node) const;
    void preorder(BSTNode<T> *node);
    void inorder(BSTNode<T> *node);
    void postorder(BSTNode<T> *node);
    void display(BSTNode<T> *node, int level);

    virtual void visit(BSTNode<T> *node) {
        assert(node != nullptr);
        std::cout << "visiting " << node->value << std::endl;
    }
};

template <typename T>
BSTNode<T>* RandomBinaryTree<T>::insert(BSTNode<T> *node, const T& item) {
    if (node == nullptr) {
        return new BSTNode<T>(item);
    }
    if (std::rand() % 2) {
        node->left = insert(node->left, item);
    } else {
        node->right = insert(node->right, item);
    }
    return node;
}

template <typename T>
BSTNode<T>* RandomBinaryTree<T>::search(BSTNode<T> *node, const T& item) const {
    if (node == nullptr || node->value == item) {
        return node;
    }
    BSTNode<T> *ptr = search(node->left, item);
    if (ptr == nullptr) {
        ptr = search(node->right, item);
    }
    return ptr;
}

template <typename T>
int RandomBinaryTree<T>::calc_leaves(BSTNode<T> *node) const {
    if (node == nullptr) {
        return 0;
    }
    if (node->left == nullptr && node->right == nullptr) {
        return 1;
    }
    return calc_leaves(node->left) + calc_leaves(node->right);
}

template <typename T>
int RandomBinaryTree<T>::calc_leaves_iter(BSTNode<T> *node) const {
    if (node == nullptr) {
        return 0;
    }
    int count = 0;
    std::stack<BSTNode<T>*> S;
    S.push(node);
    while (!S.empty()) {
        BSTNode<T> *curr = S.top();
        S.pop();
        if (curr->left == nullptr && curr->right == nullptr) {
            ++count;
        }
        if (curr->right != nullptr) {
            S.push(curr->right);
        }
        if (curr->left != nullptr) {
            S.push(curr->left);
        }
    }
    return count;
}

template <typename T>
void RandomBinaryTree<T>::preorder(BSTNode<T> *node) {
    if (node == nullptr) return;
    visit(node);
    preorder(node->left);
    preorder(node->right);
}

template <typename T>
void RandomBinaryTree<T>::inorder(BSTNode<T> *node) {
    if (node == nullptr) return;
    inorder(node->left);
    visit(node);
    inorder(node->right);
}

template <typename T>
void RandomBinaryTree<T>::postorder(BSTNode<T> *node) {
    if (node == nullptr) return;
    postorder(node->left);
    postorder(node->right);
    visit(node);
}

template <typename T>
void RandomBinaryTree<T>::preorder_iter() {
    if (root == nullptr) return;
    std::stack<BSTNode<T>*> S;
    BSTNode<T> *node = root;
    S.push(node);
    while (!S.empty()) {
        node = S.top();
        S.pop();
        visit(node);
        if (node->right != nullptr) {
            S.push(node->right);
        }
        if (node->left != nullptr) {
            S.push(node->left);
        }
    }
}

template <typename T>
void RandomBinaryTree<T>::bfs() {
    if (root == nullptr) return;
    std::queue<BSTNode<T>*> Q;
    BSTNode<T> *node = root;
    Q.push(node);
    while (!Q.empty()) {
        node = Q.front();
        Q.pop();
        visit(node);
        if (node->left != nullptr) {
            Q.push(node->left);
        }
        if (node->right != nullptr) {
            Q.push(node->right);
        }
    }
}

template <typename T>
void RandomBinaryTree<T>::display(BSTNode<T> *node, int level) {
    if (node == nullptr) return;
    display(node->right, level + 1);
    std::cout << std::string(3 * level, ' ') << node->value << std::endl;
    display(node->left, level + 1);
}

#endif