#include <iostream>
using namespace std;

const int T = 3;   // B-tree b?c 3

// ================== NODE ==================
struct BTreeNode {
    int keys[2 * T - 1];          // Các khóa
    BTreeNode* children[2 * T];   // Con
    int n;                        // S? khóa hi?n t?i
    bool leaf;                    // Có ph?i lá không

    BTreeNode(bool isLeaf) {
        leaf = isLeaf;
        n = 0;
        for (int i = 0; i < 2 * T; i++)
            children[i] = NULL;
    }
};

// ================== DUY?T ==================
void traverse(BTreeNode* root) {
    if (!root) return;

    int i;
    for (i = 0; i < root->n; i++) {
        if (!root->leaf)
            traverse(root->children[i]);
        cout << root->keys[i] << " ";
    }
    if (!root->leaf)
        traverse(root->children[i]);
}

// ================== TÁCH NODE ==================
void splitChild(BTreeNode* x, int i, BTreeNode* y) {
    BTreeNode* z = new BTreeNode(y->leaf);
    z->n = T - 1;

    for (int j = 0; j < T - 1; j++)
        z->keys[j] = y->keys[j + T];

    if (!y->leaf)
        for (int j = 0; j < T; j++)
            z->children[j] = y->children[j + T];

    y->n = T - 1;

    for (int j = x->n; j >= i + 1; j--)
        x->children[j + 1] = x->children[j];

    x->children[i + 1] = z;

    for (int j = x->n - 1; j >= i; j--)
        x->keys[j + 1] = x->keys[j];

    x->keys[i] = y->keys[T - 1];
    x->n++;
}

// ================== CHÈN KHÔNG Ð?Y ==================
void insertNonFull(BTreeNode* x, int k) {
    int i = x->n - 1;

    if (x->leaf) {
        while (i >= 0 && x->keys[i] > k) {
            x->keys[i + 1] = x->keys[i];
            i--;
        }
        x->keys[i + 1] = k;
        x->n++;
    } else {
        while (i >= 0 && x->keys[i] > k)
            i--;
        i++;

        if (x->children[i]->n == 2 * T - 1) {
            splitChild(x, i, x->children[i]);
            if (x->keys[i] < k)
                i++;
        }
        insertNonFull(x->children[i], k);
    }
}

// ================== CHÈN ==================
void insert(BTreeNode*& root, int k) {
    if (!root) {
        root = new BTreeNode(true);
        root->keys[0] = k;
        root->n = 1;
        return;
    }

    if (root->n == 2 * T - 1) {
        BTreeNode* s = new BTreeNode(false);
        s->children[0] = root;
        splitChild(s, 0, root);

        int i = 0;
        if (s->keys[0] < k)
            i++;
        insertNonFull(s->children[i], k);

        root = s;
    } else {
        insertNonFull(root, k);
    }
}

// ================== MENU ==================
void menu() {
    cout << "\n====== MENU CAY B-TREE ======\n";
    cout << "1. Chen phan tu\n";
    cout << "2. Duyet cay\n";
    cout << "0. Thoat\n";
    cout << "============================\n";
    cout << "Chon: ";
}

// ================== MAIN ==================
int main() {
    BTreeNode* root = NULL;
    int choice, x;

    do {
        menu();
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Nhap gia tri can chen: ";
            cin >> x;
            insert(root, x);
            break;

        case 2:
            cout << "Duyet cay: ";
            traverse(root);
            cout << endl;
            break;

        case 0:
            cout << "Thoat chuong trinh!\n";
            break;

        default:
            cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);

    return 0;
}
