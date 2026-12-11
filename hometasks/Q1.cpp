#include <iostream>
using namespace std;

struct Node {
    int d;
    Node* l;
    Node* r;
    Node(int x) : d(x), l(0), r(0) {}
};

Node* insertNode(Node* n, int v, bool& dup) {
    if (!n) return new Node(v);
    if (v < n->d) n->l = insertNode(n->l, v, dup);
    else if (v > n->d) n->r = insertNode(n->r, v, dup);
    else dup = true;
    return n;
}

void inorder(Node* n) {
    if (!n) return;
    inorder(n->l);
    cout << n->d << " ";
    inorder(n->r);
}

void preorder(Node* n, int* a, int& k) {
    if (!n) return;
    a[k++] = n->d;
    preorder(n->l, a, k);
    preorder(n->r, a, k);
}

bool same(Node* a, Node* b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    return a->d == b->d && same(a->l, b->l) && same(a->r, b->r);
}

int main() {
    int in[] = {50, 30, 70, 20, 40, 60, 80, 30, 65};
    int n = 9;
    Node* root = 0;
    for (int i = 0; i < n; i++) {
        bool dup = false;
        root = insertNode(root, in[i], dup);
        if (dup) cout << "Already issued: " << in[i] << endl;
    }
    cout << "Calling list: ";
    inorder(root);
    cout << endl;

    int b[100], k = 0;
    preorder(root, b, k);
    cout << "Backup list: ";
    for (int i = 0; i < k; i++) cout << b[i] << " ";
    cout << endl;

    Node* r2 = 0;
    for (int i = 0; i < k; i++) {
        bool d = false;
        r2 = insertNode(r2, b[i], d);
    }
    cout << (same(root, r2) ? "Backup is safe" : "Backup is wrong") << endl;
    return 0;
}
