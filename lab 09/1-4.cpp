/*
================================================================================
TASK-0: WHY AVL?
================================================================================
Standard BSTs degenerate into skewed linked lists on sorted inputs, degrading
operations to O(n) time. AVL trees maintain a strict height balance factor
(-1, 0, +1) via rotations, guaranteeing O(log n) search, insertion, and deletion.

EXPLANATION OF CONVERSION & ROTATIONS:
1. Node Linking & Temporary Pointers:
   - In rightRotate(Node* y): Pointer 'x' stores y->left (the new subtree root),
     and 'T2' stores x->right (the inner subtree). Then x->right links to y, and
     y->left adopts T2 to preserve BST ordering (x < T2 < y).
   - In leftRotate(Node* x): Pointer 'y' stores x->right, and 'T2' stores y->left.
     Then y->left links to x, and x->right adopts T2.
2. Correspondence to Original Tree Nodes:
   - Tree A (30 -> 20 -> 10): Single Right Rotation. Unbalanced root 30 = y,
     pivot child 20 = x, and 20's right child (nullptr) = T2.
   - Tree B (30 -> 10 -> 20): Double Rotation (Left-Right). First, leftRotate(10)
     maps 10 = x and 20 = y; then rightRotate(30) maps 30 = y and 20 = x.
3. Returned Node:
   - The rotation function returns 'x' (in rightRotate) or 'y' (in leftRotate)
     because rotation elevates that child node to become the new root of the
     balanced subtree. Returning this pointer lets the parent recursive call
     re-attach the balanced subtree seamlessly into the main tree.

================================================================================
TASK-1: STUDENT RECORDS AVL INSERTION (ROLL NUMBER 15)
================================================================================
Initial AVL Tree (10, 20, 30, 40, 50):
      20
     /  \
   10    40
        /  \
      30    50

1. Insertion Walkthrough for Roll Number 15:
   - Compare 15 with root 20 (15 < 20) -> move left to 10.
   - Compare 15 with 10 (15 > 10) -> insert 15 as the right child of 10.
   - Balance factors remain valid: BF(15)=0, BF(10)=-1, BF(20)=0.
2. Height of the AVL Tree after inserting 15:
   - Height = 3 (counting nodes along longest path 20 -> 10 -> 15; or 2 edges).
3. Resulting AVL Tree after applying Left Rotation on subtree at 10:
      20
     /  \
   15    40
   /    /  \
 10   30    50

================================================================================
TASK-3: STEP-BY-STEP WALKTHROUGH (10, 5, 15, 3, 7 + INSERT 12)
================================================================================
1. Insert 12: 12 > 10 (go right to 15), 12 < 15 (insert as left child of 15).
2. Balance Factor (Height_Left - Height_Right) for each node:
   - Node 3:  0 - 0 =  0
   - Node 7:  0 - 0 =  0
   - Node 12: 0 - 0 =  0
   - Node 5:  1 - 1 =  0
   - Node 15: 1 - 0 = +1
   - Node 10: 2 - 2 =  0
3. Height of the Tree: 3 (nodes) / 2 (edges).
4. Rotations Required: None (all balance factors are within {-1, 0, +1}).
5. Final Balanced AVL Tree:
        10
       /  \
      5    15
     / \   /
    3   7 12
================================================================================
*/

#include <iostream>
#include <algorithm>
using namespace std;

class Node {
public:
    int key;
    Node *left, *right;
    int height;
    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
public:
    Node* root = nullptr;

    int height(Node* n) { return n ? n->height : 0; }

    void updateHeight(Node* n) {
        if (n) n->height = 1 + max(height(n->left), height(n->right));
    }

    int getBalance(Node* n) {
        return n ? height(n->left) - height(n->right) : 0;
    }

    // Single Right Rotation (LL)
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // Single Left Rotation (RR)
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // -------------------------------------------------------------------------
    // TASK-0: Convert any existing BST into an AVL Tree (No insertion logic)
    // -------------------------------------------------------------------------
    Node* convertBSTtoAVL(Node* node) {
        if (!node) return nullptr;

        node->left = convertBSTtoAVL(node->left);
        node->right = convertBSTtoAVL(node->right);
        updateHeight(node);

        int bf = getBalance(node);

        if (bf > 1) {
            if (getBalance(node->left) < 0)
                node->left = leftRotate(node->left); // LR case
            return rightRotate(node);                // LL case
        }
        if (bf < -1) {
            if (getBalance(node->right) > 0)
                node->right = rightRotate(node->right); // RL case
            return leftRotate(node);                    // RR case
        }
        return node;
    }

    // Standard AVL Insertion (Used in Task-2)
    Node* insert(Node* node, int key) {
        if (!node) return new Node(key);
        if (key < node->key) node->left = insert(node->left, key);
        else if (key > node->key) node->right = insert(node->right, key);
        else return node;

        updateHeight(node);
        int bf = getBalance(node);

        if (bf > 1 && key < node->left->key) return rightRotate(node);
        if (bf < -1 && key > node->right->key) return leftRotate(node);
        if (bf > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (bf < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    // -------------------------------------------------------------------------
    // TASK-2: Left Rotation on Root
    // -------------------------------------------------------------------------
    void rotateRootLeft() {
        if (root && root->right) {
            root = leftRotate(root);
        }
    }

    void preOrder(Node* n) {
        if (!n) return;
        cout << n->key << " ";
        preOrder(n->left);
        preOrder(n->right);
    }

    // -------------------------------------------------------------------------
    // TASK-4: k-th Smallest, k-th Largest, and Left/Right Heights from Root
    // -------------------------------------------------------------------------
    void findKthSmallest(Node* n, int& k, int& res) {
        if (!n || k <= 0) return;
        findKthSmallest(n->left, k, res);
        if (--k == 0) { res = n->key; return; }
        findKthSmallest(n->right, k, res);
    }

    void findKthLargest(Node* n, int& k, int& res) {
        if (!n || k <= 0) return;
        findKthLargest(n->right, k, res);
        if (--k == 0) { res = n->key; return; }
        findKthLargest(n->left, k, res);
    }

    void task4Analysis(int k) {
        if (!root) return;
        int k1 = k, smallest = -1;
        int k2 = k, largest = -1;
        findKthSmallest(root, k1, smallest);
        findKthLargest(root, k2, largest);

        cout << k << "-th Smallest Key: " << smallest << endl;
        cout << k << "-th Largest Key:  " << largest << endl;
        cout << "Left Side Height from Root:  " << height(root->left) << endl;
        cout << "Right Side Height from Root: " << height(root->right) << endl;
    }
};

int main() {
    // --- TASK-0 EXECUTION ---
    AVLTree task0Tree;
    // Hard-coded BST A (30 -> 20 -> 10)
    Node* bstA = new Node(30);
    bstA->left = new Node(20);
    bstA->left->left = new Node(10);
    bstA = task0Tree.convertBSTtoAVL(bstA);

    // Hard-coded BST B (30 -> 10 -> 20)
    Node* bstB = new Node(30);
    bstB->left = new Node(10);
    bstB->left->right = new Node(20);
    bstB = task0Tree.convertBSTtoAVL(bstB);

    cout << "Task-0 Converted BST A Pre-order: ";
    task0Tree.preOrder(bstA);
    cout << "\nTask-0 Converted BST B Pre-order: ";
    task0Tree.preOrder(bstB);
    cout << "\n\n";

    // --- TASK-2 & TASK-4 EXECUTION ---
    AVLTree tree;
    int elements[] = {50, 30, 70, 20, 40, 60, 80};
    for (int val : elements) tree.root = tree.insert(tree.root, val);

    tree.root = tree.insert(tree.root, 55); // Insert 55
    tree.rotateRootLeft();                   // Perform left rotation on root

    cout << "Task-2 Tree after inserting 55 & rotating root left (Pre-order): ";
    tree.preOrder(tree.root);
    cout << "\n\n";

    cout << "Task-4 Analysis (for k = 2):" << endl;
    tree.task4Analysis(2);

    return 0;
}