#include <iostream>
#include <queue>
using namespace std;

enum Color { RED, BLACK };

struct RBNode {
    int key;
    Color color;
    RBNode *left, *right, *parent;
    RBNode(int k=0): key(k), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RBTree {
private:
    RBNode *root;
    RBNode *NIL; // sentinel

    void leftRotate(RBNode* x) {
        RBNode* y = x->right;
        x->right = y->left;
        if (y->left != NIL) y->left->parent = x;

        y->parent = x->parent;
        if (x->parent == NIL) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    void rightRotate(RBNode* x) {
        RBNode* y = x->left;
        x->left = y->right;
        if (y->right != NIL) y->right->parent = x;

        y->parent = x->parent;
        if (x->parent == NIL) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;

        y->right = x;
        x->parent = y;
    }

    void insertFix(RBNode* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                RBNode* y = z->parent->parent->right; // uncle
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        leftRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            } else {
                RBNode* y = z->parent->parent->left; // uncle
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rightRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(RBNode* u, RBNode* v) {
        if (u->parent == NIL) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    RBNode* minimum(RBNode* x) {
        while (x->left != NIL) x = x->left;
        return x;
    }

    void deleteFix(RBNode* x) {
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                RBNode* w = x->parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                RBNode* w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    void inorder(RBNode* x) const {
        if (x == NIL) return;
        inorder(x->left);
        cout << x->key << (x->color == RED ? "(R) " : "(B) ");
        inorder(x->right);
    }

    RBNode* searchNode(int key) const {
        RBNode* cur = root;
        while (cur != NIL) {
            if (key == cur->key) return cur;
            cur = (key < cur->key) ? cur->left : cur->right;
        }
        return NIL;
    }

public:
    RBTree() {
        NIL = new RBNode();
        NIL->color = BLACK;
        NIL->left = NIL->right = NIL->parent = NIL;
        root = NIL;
    }

    void insert(int key) {
        // không chèn trùng
        if (searchNode(key) != NIL) return;

        RBNode* z = new RBNode(key);
        z->left = z->right = NIL;

        RBNode* y = NIL;
        RBNode* x = root;

        while (x != NIL) {
            y = x;
            x = (z->key < x->key) ? x->left : x->right;
        }

        z->parent = y;
        if (y == NIL) root = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;

        z->color = RED;
        insertFix(z);
    }

    void remove(int key) {
        RBNode* z = searchNode(key);
        if (z == NIL) return;

        RBNode* y = z;
        Color yOriginalColor = y->color;
        RBNode* x = NIL;

        if (z->left == NIL) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == NIL) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOriginalColor = y->color;
            x = y->right;

            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }

        delete z;
        if (yOriginalColor == BLACK) deleteFix(x);
    }

    void printInorder() const {
        inorder(root);
        cout << "\n";
    }

    void printLevelOrder() const {
        if (root == NIL) { cout << "(empty)\n"; return; }
        queue<RBNode*> q;
        q.push(root);
        while (!q.empty()) {
            int sz = (int)q.size();
            while (sz--) {
                RBNode* u = q.front(); q.pop();
                cout << u->key << (u->color == RED ? "(R) " : "(B) ");
                if (u->left != NIL) q.push(u->left);
                if (u->right != NIL) q.push(u->right);
            }
            cout << "\n";
        }
    }
};

int main() {
    RBTree t;
    while (true) {
        cout << "\n===== RED-BLACK TREE MENU =====\n";
        cout << "1. Chen (Insert)\n";
        cout << "2. Xoa (Delete)\n";
        cout << "3. Inorder (co mau)\n";
        cout << "4. Level-order (de nhin cau truc)\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";

        int c; cin >> c;
        if (c == 0) break;
        if (c == 1) {
            int x; cout << "Nhap gia tri can chen: "; cin >> x;
            t.insert(x);
        } else if (c == 2) {
            int x; cout << "Nhap gia tri can xoa: "; cin >> x;
            t.remove(x);
        } else if (c == 3) {
            t.printInorder();
        } else if (c == 4) {
            t.printLevelOrder();
        } else {
            cout << "Lua chon khong hop le.\n";
        }
    }
    return 0;
}
