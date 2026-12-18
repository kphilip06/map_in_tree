#ifndef SPLAY_TREE_HPP
#define SPLAY_TREE_HPP

template <typename T>
class SplayTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node* parent;

        explicit Node(const T& val, Node* p = nullptr)
            : data(val), left(nullptr), right(nullptr), parent(p) {}
    };

    Node* root = nullptr;

    void leftRotate(Node* x) {
        Node* y = x->right;
        if (!y) return;

        x->right = y->left;
        if (y->left) y->left->parent = x;

        y->parent = x->parent;
        if (!x->parent) {
            root = y;
        } else if (x == x->parent->left) {
            x->parent->left = y;
        } else {
            x->parent->right = y;
        }

        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* x) {
        Node* y = x->left;
        if (!y) return;

        x->left = y->right;
        if (y->right) y->right->parent = x;

        y->parent = x->parent;
        if (!x->parent) {
            root = y;
        } else if (x == x->parent->right) {
            x->parent->right = y;
        } else {
            x->parent->left = y;
        }

        y->right = x;
        x->parent = y;
    }

    void splay(Node* x) {
        while (x && x->parent) {
            Node* p = x->parent;
            Node* g = p->parent;

            if (!g) {
                // Zig
                if (x == p->left) rightRotate(p);
                else leftRotate(p);
            } else if (x == p->left && p == g->left) {
                // Zig-Zig (left-left)
                rightRotate(g);
                rightRotate(p);
            } else if (x == p->right && p == g->right) {
                // Zig-Zig (right-right)
                leftRotate(g);
                leftRotate(p);
            } else if (x == p->right && p == g->left) {
                // Zig-Zag (left-right)
                leftRotate(p);
                rightRotate(g);
            } else {
                // Zig-Zag (right-left)
                rightRotate(p);
                leftRotate(g);
            }
        }
    }

    Node* subtreeMax(Node* node) const {
        while (node && node->right) node = node->right;
        return node;
    }

    Node* findNode(const T& key) {
        Node* curr = root;
        Node* lastVisited = nullptr;

        while (curr) {
            lastVisited = curr;
            if (key == curr->data) {
                splay(curr);
                return curr;
            } else if (key < curr->data) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        if (lastVisited) splay(lastVisited);
        return nullptr;
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    SplayTree() = default;
    ~SplayTree() { destroy(root); }

    void insert(const T& val) {
        if (!root) {
            root = new Node(val);
            return;
        }

        Node* curr = root;
        Node* parent = nullptr;

        while (curr) {
            parent = curr;
            if (val == curr->data) {
                curr->data = val; // Update existing value
                splay(curr);
                return;
            } else if (val < curr->data) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        Node* newNode = new Node(val, parent);
        if (val < parent->data) parent->left = newNode;
        else parent->right = newNode;

        splay(newNode);
    }

    T* search(const T& key) {
        Node* found = findNode(key);
        return found ? &(found->data) : nullptr;
    }

    bool remove(const T& key) {
        Node* target = findNode(key);
        if (!target) return false;

        Node* leftSub = target->left;
        Node* rightSub = target->right;
        delete target;

        if (!leftSub) {
            root = rightSub;
            if (root) root->parent = nullptr;
        } else {
            leftSub->parent = nullptr;
            root = leftSub;
            Node* maxNode = subtreeMax(leftSub);
            splay(maxNode);
            maxNode->right = rightSub;
            if (rightSub) rightSub->parent = maxNode;
        }

        return true;
    }
};

#endif