#include <iostream>
using namespace std;

struct Tree {
    int key;
    Tree *left;
    Tree *right;
};

Tree *createNode(int key) {
    Tree *node = new Tree;
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Task 1: every internal node has exactly one child.
// Odd value -> the child is the left one, even value -> the right one.
Tree *buildTask1(int *a, int n) {
    Tree *root = createNode(a[0]);
    Tree *cur = root;
    for (int i = 1; i < n; i++) {
        Tree *node = createNode(a[i]);
        if (cur->key % 2 != 0) cur->left = node;
        else cur->right = node;
        cur = node;
    }
    return root;
}

// Task 2: every internal node has a leaf child and an internal child.
// Odd value -> the left child is the leaf, even value -> the right child is the leaf.
// For each internal node the leaf is created first, then the internal child (if it exists).
Tree *buildTask2(int *a, int n) {
    Tree *root = createNode(a[0]);
    Tree *cur = root;
    int i = 1;
    while (cur != NULL && i < n) {
        Tree *leaf = createNode(a[i++]);
        Tree *inner = NULL;
        if (i < n) inner = createNode(a[i++]);
        if (cur->key % 2 != 0) {
            cur->left = leaf;
            cur->right = inner;
        } else {
            cur->right = leaf;
            cur->left = inner;
        }
        cur = inner;
    }
    return root;
}

void printTree(Tree *root, int level) {
    if (root == NULL) return;
    printTree(root->right, level + 1);
    for (int i = 0; i < level; i++) cout << "    ";
    cout << root->key << endl;
    printTree(root->left, level + 1);
}

void inorder(Tree *root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

void preorder(Tree *root) {
    if (root == NULL) return;
    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Tree *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->key << " ";
}

Tree *destroy(Tree *root) {
    if (root == NULL) return NULL;
    destroy(root->left);
    destroy(root->right);
    delete root;
    return NULL;
}

int main() {
    int choice;
    do {
        cout << endl << "===== INDEPENDENT WORK =====" << endl;
        cout << "1. Task 1 (one child: odd - left, even - right)" << endl;
        cout << "2. Task 2 (leaf + internal child)" << endl;
        cout << "0. Exit" << endl;
        cout << "Your choice: ";
        cin >> choice;
        if (choice == 1 || choice == 2) {
            int n;
            cout << "Enter N (N > 0): ";
            cin >> n;
            if (n <= 0) {
                cout << "N must be greater than 0." << endl;
                continue;
            }
            int *a = new int[n];
            cout << "Enter " << n << " values: ";
            for (int i = 0; i < n; i++) cin >> a[i];
            Tree *root;
            if (choice == 1) root = buildTask1(a, n);
            else root = buildTask2(a, n);
            cout << "Tree (root on the left, right subtree on top):" << endl;
            printTree(root, 0);
            cout << "Inorder:   "; inorder(root); cout << endl;
            cout << "Preorder:  "; preorder(root); cout << endl;
            cout << "Postorder: "; postorder(root); cout << endl;
            root = destroy(root);
            delete[] a;
        } else if (choice != 0) {
            cout << "Wrong choice. Try again." << endl;
        }
    } while (choice != 0);
    return 0;
}
