#include "bst.h"
#include <iostream>
using std::cout;

bool insertBST(BSTNode*& root, const ContainerInfo& info, const string& shipCode, bool loaded) {
    if (root == nullptr) {
        root = new BSTNode{info, shipCode, loaded, nullptr, nullptr};
        return true;
    }
    if (info.number == root->info.number) return false;
    if (info.number < root->info.number) return insertBST(root->left, info, shipCode, loaded);
    return insertBST(root->right, info, shipCode, loaded);
}

BSTNode* searchBST(BSTNode* root, int number) {
    BSTNode* current = root;
    while (current != nullptr && current->info.number != number) {
        if (number < current->info.number) current = current->left;
        else current = current->right;
    }
    return current;
}

bool deleteBST(BSTNode*& root, int number) {
    if (root == nullptr) return false;
    if (number < root->info.number) return deleteBST(root->left, number);
    if (number > root->info.number) return deleteBST(root->right, number);
    if (root->left == nullptr || root->right == nullptr) {
        BSTNode* old = root;
        root = root->left == nullptr ? root->right : root->left;
        delete old;
        return true;
    }
    BSTNode* successor = root->right;
    while (successor->left != nullptr) {
        successor = successor->left;
    }
    root->info = successor->info;
    root->shipCode = successor->shipCode;
    root->loaded = successor->loaded;
    return deleteBST(root->right, successor->info.number);
}

void printBSTNode(const BSTNode* node) {
    cout << "#" << node->info.number << " | " << (node->loaded ? "DIMUAT" : "DIBONGKAR")
         << " | kapal: " << (node->loaded ? node->shipCode : "-") << "\n";
}
void inorderBST(const BSTNode* root) {
    if (root != nullptr) { inorderBST(root->left); printBSTNode(root); inorderBST(root->right); }
}
void preorderBST(const BSTNode* root) {
    if (root != nullptr) { printBSTNode(root); preorderBST(root->left); preorderBST(root->right); }
}
void postorderBST(const BSTNode* root) {
    if (root != nullptr) { postorderBST(root->left); postorderBST(root->right); printBSTNode(root); }
}
const BSTNode* minimumBST(const BSTNode* root) {
    const BSTNode* current = root;
    while (current != nullptr && current->left != nullptr) current = current->left;
    return current;
}
const BSTNode* maximumBST(const BSTNode* root) {
    const BSTNode* current = root;
    while (current != nullptr && current->right != nullptr) current = current->right;
    return current;
}
int heightBST(const BSTNode* root) {
    if (root == nullptr) return 0;
    int left = heightBST(root->left);
    int right = heightBST(root->right);
    return 1 + (left > right ? left : right);
}
int countBST(const BSTNode* root) {
    if (root == nullptr) return 0;
    return 1 + countBST(root->left) + countBST(root->right);
}
void clearBST(BSTNode*& root) {
    if (root != nullptr) {
        clearBST(root->left);
        clearBST(root->right);
        delete root;
        root = nullptr;
    }
}
