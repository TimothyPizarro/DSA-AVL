/*Timothy Pizarro
 * DSA '26
 * CS - 3353-2303*/

#include <iostream>
#include <stack>
#include <algorithm>
#include <cmath>

class AVLTree {
    struct TNode {
        int data, height;
        TNode *left, *right;
        TNode(int val) : data(val), height(1), left(nullptr), right(nullptr) {}
    };

    TNode* root = nullptr;
    int size = 0;

    // Helper: Handle null as 0
    int getHeight(TNode* n) {
        return (n == nullptr) ? 0 : n->height;
    }

    void updateHeight(TNode* n) {
        if (n != nullptr) {
            n->height = 1 + std::max(getHeight(n->left), getHeight(n->right));
        }
    }

    int getBalance(TNode* n) {
        return (n == nullptr) ? 0 : getHeight(n->left) - getHeight(n->right);
    }

    // --- Rotations ---
    TNode* rotateRight(TNode* y) {
        TNode* x = y->left;
        TNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    TNode* rotateLeft(TNode* x) {
        TNode* y = x->right;
        TNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // --- Automatic Rebalancing ---
    TNode* rebalance(TNode* node) {
        if (!node) return nullptr;
        updateHeight(node);
        int balance = getBalance(node);

        // Left Heavy
        if (balance > 1) {
            if (getBalance(node->left) < 0)
                node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        // Right Heavy
        if (balance < -1) {
            if (getBalance(node->right) > 0)
                node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    TNode* insertHelper(TNode* node, int item) {
        if (node == nullptr) {
            size++;
            return new TNode(item);
        }
        if (item < node->data)
            node->left = insertHelper(node->left, item);
        else if (item > node->data)
            node->right = insertHelper(node->right, item);
        else {
            std::cout << "Already Exists. Insert Aborted." << std::endl;
            return node;
        }
        return rebalance(node);
    }

    TNode* deleteHelper(TNode* node, int item) {
        if (node == nullptr) {
            std::cout << "Item not found." << std::endl;
            return nullptr;
        }
        if (item < node->data) {
            node->left = deleteHelper(node->left, item);
        } else if (item > node->data) {
            node->right = deleteHelper(node->right, item);
        } else {
            // Case: 0 or 1 child
            if (node->left == nullptr || node->right == nullptr) {
                TNode* temp = (node->left) ? node->left : node->right;
                if (temp == nullptr) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }
                delete temp;
                size--;
            } else {
                // Case: 2 children
                TNode* temp = node->right;
                while (temp->left != nullptr) temp = temp->left;
                node->data = temp->data;
                node->right = deleteHelper(node->right, temp->data);
            }
        }
        if (node == nullptr) return nullptr;
        return rebalance(node);
    }


    int checkBalanceHeight(TNode* node) {
        if (node == nullptr) return 0;
        int leftH = checkBalanceHeight(node->left);
        if (leftH == -2) return -2;
        int rightH = checkBalanceHeight(node->right);
        if (rightH == -2) return -2;
        if (std::abs(leftH - rightH) > 1) return -2;
        return 1 + std::max(leftH, rightH);
    }

public:
    void insert(int item) { root = insertHelper(root, item); }
    void remove(int item) { root = deleteHelper(root, item); }
    void applyRebalance() { root = rebalance(root); } 
    int getSize() { return size; }
    int height() { return getHeight(root); }
    bool isBalanced() { return checkBalanceHeight(root) != -2; }
    bool contains(int item) {
        TNode* curr = root;
        while (curr != nullptr) {
            if (item == curr->data) return true;
            curr = (item < curr->data) ? curr->left : curr->right;
        }
        return false;
    }

    void printInOrder() {
        if (root == nullptr) {
            std::cout << "Tree is empty." << std::endl;
            return;
        }
        std::stack<TNode*> s;
        TNode* curr = root;
        while (curr != nullptr || !s.empty()) {
            while (curr != nullptr) {
                s.push(curr);
                curr = curr->left;
            }
            curr = s.top();
            s.pop();
            std::cout << curr->data << " ";
            curr = curr->right;
        }
        std::cout << std::endl;
    }
};

int main() {
    AVLTree tree;
    int defaults[] = {10, 20, 30, 40, 50, 25};
    for (int v : defaults) tree.insert(v);

    int choice, val;
    while (true) {
        std::cout << "--- AVL Tree Menu ---" << std::endl;
        std::cout << "[1] Insert" << std::endl;
        std::cout << "[2] Delete" << std::endl;
        std::cout << "[3] Balanced" << std::endl;
        std::cout << "[4] Print Order" << std::endl;
        std::cout << "[5] Contains" << std::endl;
        std::cout << "[6] Exit" << std::endl;
        std::cout << "Choice: ";
        
        if (!(std::cin >> choice)) break;

        switch (choice) {
            case 1:
                std::cout << "Value: "; std::cin >> val;
                tree.insert(val);
                tree.printInOrder();
                break;
            case 2:
                std::cout << "Value: "; std::cin >> val;
                tree.remove(val);
                tree.printInOrder();
                break;
           case 3:
                std::cout << "--- Tree Stats ---" << std::endl;
                std::cout << "Nodes: " << tree.getSize() << std::endl;
                std::cout << "Height: " << tree.height() << std::endl;

                if (tree.isBalanced()) {
                    std::cout << "Perfectly balanced, as all things should be." << std::endl;
                } else {
                    std::cout << "Tree is not balanced. Rebalancing..." << std::endl;
                    int passes = 0;
                    while (!tree.isBalanced()) {
                        tree.applyRebalance();
                        passes++;
                    }
                    std::cout << "Rebalanced after " << passes << " pass(es)." << std::endl;
                    std::cout << "New Balanced Height: " << tree.height() << std::endl;
                }
                tree.printInOrder();
                break;           
           case 4: 
                tree.printInOrder(); 
                break;
            case 5:
                std::cout << "Search: "; std::cin >> val;
                std::cout << (tree.contains(val) ? "Found!" : "Not Found.") << std::endl;
                break;
            case 6: 
                return 0;
            default: 
                std::cout << "Invalid choice." << std::endl;
        }
    }
    return 0;
}
