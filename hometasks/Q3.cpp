#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int d;
    Node* l;
    Node* r;
    Node(int x) : d(x), l(0), r(0) {}
};

Node* insertNode(Node* n, int v) {
    if (!n) return new Node(v);
    if (v < n->d) n->l = insertNode(n->l, v);
    else if (v > n->d) n->r = insertNode(n->r, v);
    return n;
}

Node* minNode(Node* n) {
    while (n->l) n = n->l;
    return n;
}

Node* removeNode(Node* n, int v, int& kind, int& rep) {
    if (!n) {
        kind = -1;
        return 0;
    }
    if (v < n->d) {
        n->l = removeNode(n->l, v, kind, rep);
        return n;
    }
    if (v > n->d) {
        n->r = removeNode(n->r, v, kind, rep);
        return n;
    }
    if (!n->l && !n->r) {
        kind = 0;
        delete n;
        return 0;
    }
    if (!n->l || !n->r) {
        kind = 1;
        Node* c = n->l ? n->l : n->r;
        delete n;
        return c;
    }
    kind = 2;
    Node* s = minNode(n->r);
    rep = s->d;
    n->d = s->d;
    int k2, r2;
    n->r = removeNode(n->r, s->d, k2, r2);
    return n;
}

void preorder(Node* n) {
    if (!n) return;
    cout << n->d << " ";
    preorder(n->l);
    preorder(n->r);
}

int height(Node* n) {
    if (!n) return -1;
    return 1 + max(height(n->l), height(n->r));
}

int main() {
    int in[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};
    int rm[] = {20, 70, 30, 50, 99};
    Node* root = 0;
    for (int i = 0; i < 10; i++) root = insertNode(root, in[i]);

    int cNone = 0, cOne = 0, cTwo = 0;
    for (int i = 0; i < 5; i++) {
        int kind = -1, rep = 0;
        root = removeNode(root, rm[i], kind, rep);
        cout << rm[i] << " ";
        if (kind == -1) cout << "Code not found";
        else if (kind == 0) {
            cout << "no sub-branch";
            cNone++;
        } else if (kind == 1) {
            cout << "one sub-branch";
            cOne++;
        } else {
            cout << "two sub-branches, replaced by " << rep;
            cTwo++;
        }
        cout << endl;
    }
    cout << "Remaining: ";
    preorder(root);
    cout << endl;
    cout << "Height " << height(root) << endl;
    cout << "Kinds: none " << cNone << ", one " << cOne << ", two " << cTwo << endl;
    return 0;
}
