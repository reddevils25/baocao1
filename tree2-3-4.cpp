#include <iostream>
using namespace std;

class BTreeNode {
public:
    int keys[3];          
    BTreeNode* child[4]; 
    int n;               
    bool leaf;

    BTreeNode(bool leaf) {
        this->leaf = leaf;
        n = 0;
        for (int i = 0; i < 4; i++)
            child[i] = NULL;
    }

    void traverse() {
        int i;
        for (i = 0; i < n; i++) {
            if (!leaf)
                child[i]->traverse();
            cout << keys[i] << " ";
        }
        if (!leaf)
            child[i]->traverse();
    }

    BTreeNode* search(int k) {
        int i = 0;
        while (i < n && k > keys[i])
            i++;

        if (i < n && keys[i] == k)
            return this;

        if (leaf)
            return NULL;

        return child[i]->search(k);
    }

    void insertNonFull(int k);
    void splitChild(int i, BTreeNode* y);
    void remove(int k);
    void removeFromLeaf(int idx);
    void removeFromNonLeaf(int idx);
    int getPred(int idx);
    int getSucc(int idx);
    void fill(int idx);
    void borrowFromPrev(int idx);
    void borrowFromNext(int idx);
    void merge(int idx);
};

class BTree {
public:
    BTreeNode* root;

    BTree() {
        root = NULL;
    }

    void traverse() {
        if (root != NULL)
            root->traverse();
    }

    void insert(int k);
    void remove(int k);
};



void BTreeNode::insertNonFull(int k) {
    int i = n - 1;

    if (leaf) {
        while (i >= 0 && keys[i] > k) {
            keys[i + 1] = keys[i];
            i--;
        }
        keys[i + 1] = k;
        n++;
    } else {
        while (i >= 0 && keys[i] > k)
            i--;

        if (child[i + 1]->n == 3) {
            splitChild(i + 1, child[i + 1]);
            if (keys[i + 1] < k)
                i++;
        }
        child[i + 1]->insertNonFull(k);
    }
}

void BTreeNode::splitChild(int i, BTreeNode* y) {
    BTreeNode* z = new BTreeNode(y->leaf);
    z->n = 1;

    z->keys[0] = y->keys[2];

    if (!y->leaf) {
        z->child[0] = y->child[2];
        z->child[1] = y->child[3];
    }

    y->n = 1;

    for (int j = n; j >= i + 1; j--)
        child[j + 1] = child[j];

    child[i + 1] = z;

    for (int j = n - 1; j >= i; j--)
        keys[j + 1] = keys[j];

    keys[i] = y->keys[1];
    n++;
}

void BTree::insert(int k) {
    if (root == NULL) {
        root = new BTreeNode(true);
        root->keys[0] = k;
        root->n = 1;
    } else {
        if (root->n == 3) {
            BTreeNode* s = new BTreeNode(false);
            s->child[0] = root;
            s->splitChild(0, root);

            int i = 0;
            if (s->keys[0] < k)
                i++;
            s->child[i]->insertNonFull(k);

            root = s;
        } else
            root->insertNonFull(k);
    }
}



void BTreeNode::remove(int k) {
    int idx = 0;
    while (idx < n && keys[idx] < k)
        idx++;

    if (idx < n && keys[idx] == k) {
        if (leaf)
            removeFromLeaf(idx);
        else
            removeFromNonLeaf(idx);
    } else {
        if (leaf) {
            cout << "Khong tim thay\n";
            return;
        }

        bool flag = ((idx == n) ? true : false);

        if (child[idx]->n < 2)
            fill(idx);

        if (flag && idx > n)
            child[idx - 1]->remove(k);
        else
            child[idx]->remove(k);
    }
}

void BTreeNode::removeFromLeaf(int idx) {
    for (int i = idx + 1; i < n; i++)
        keys[i - 1] = keys[i];
    n--;
}

void BTreeNode::removeFromNonLeaf(int idx) {
    int k = keys[idx];

    if (child[idx]->n >= 2) {
        int pred = getPred(idx);
        keys[idx] = pred;
        child[idx]->remove(pred);
    } else if (child[idx + 1]->n >= 2) {
        int succ = getSucc(idx);
        keys[idx] = succ;
        child[idx + 1]->remove(succ);
    } else {
        merge(idx);
        child[idx]->remove(k);
    }
}

int BTreeNode::getPred(int idx) {
    BTreeNode* cur = child[idx];
    while (!cur->leaf)
        cur = cur->child[cur->n];
    return cur->keys[cur->n - 1];
}

int BTreeNode::getSucc(int idx) {
    BTreeNode* cur = child[idx + 1];
    while (!cur->leaf)
        cur = cur->child[0];
    return cur->keys[0];
}

void BTreeNode::fill(int idx) {
    if (idx != 0 && child[idx - 1]->n >= 2)
        borrowFromPrev(idx);
    else if (idx != n && child[idx + 1]->n >= 2)
        borrowFromNext(idx);
    else {
        if (idx != n)
            merge(idx);
        else
            merge(idx - 1);
    }
}

void BTreeNode::borrowFromPrev(int idx) {
    BTreeNode* c = child[idx];
    BTreeNode* s = child[idx - 1];

    for (int i = c->n - 1; i >= 0; --i)
        c->keys[i + 1] = c->keys[i];

    if (!c->leaf) {
        for (int i = c->n; i >= 0; --i)
            c->child[i + 1] = c->child[i];
    }

    c->keys[0] = keys[idx - 1];

    if (!c->leaf)
        c->child[0] = s->child[s->n];

    keys[idx - 1] = s->keys[s->n - 1];

    c->n += 1;
    s->n -= 1;
}

void BTreeNode::borrowFromNext(int idx) {
    BTreeNode* c = child[idx];
    BTreeNode* s = child[idx + 1];

    c->keys[c->n] = keys[idx];

    if (!c->leaf)
        c->child[c->n + 1] = s->child[0];

    keys[idx] = s->keys[0];

    for (int i = 1; i < s->n; ++i)
        s->keys[i - 1] = s->keys[i];

    if (!s->leaf) {
        for (int i = 1; i <= s->n; ++i)
            s->child[i - 1] = s->child[i];
    }

    c->n += 1;
    s->n -= 1;
}

void BTreeNode::merge(int idx) {
    BTreeNode* c = child[idx];
    BTreeNode* s = child[idx + 1];

    c->keys[1] = keys[idx];
    c->keys[2] = s->keys[0];

    if (!c->leaf) {
        c->child[2] = s->child[0];
        c->child[3] = s->child[1];
    }

    for (int i = idx + 1; i < n; ++i)
        keys[i - 1] = keys[i];

    for (int i = idx + 2; i <= n; ++i)
        child[i - 1] = child[i];

    c->n = 3;
    n--;

    delete s;
}

void BTree::remove(int k) {
    if (!root) {
        cout << "Cay rong\n";
        return;
    }

    root->remove(k);

    if (root->n == 0) {
        BTreeNode* tmp = root;
        if (root->leaf)
            root = NULL;
        else
            root = root->child[0];

        delete tmp;
    }
}



int main() {
    BTree t;
    int ch, x;

    while (true) {
        cout << "\n1. Chen\n2. Xoa\n3. In cay\n4. Thoat\nChon: ";
        cin >> ch;

        switch (ch) {
        case 1:
            cout << "Nhap gia tri: ";
            cin >> x;
            t.insert(x);
            break;
        case 2:
            cout << "Nhap gia tri xoa: ";
            cin >> x;
            t.remove(x);
            break;
        case 3:
            t.traverse();
            cout << endl;
            break;
        case 4:
            return 0;
        }
    }
}
