#include <iostream>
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

int main() {
    int in[] = {45, 20, 60, 10, 30, 50, 70, 25, 35};
    int q[] = {35, 55, 5, 70};
    Node* root = 0;
    for (int i = 0; i < 9; i++) root = insertNode(root, in[i]);

    for (int i = 0; i < 4; i++) {
        Node* c = root;
        int cnt = 0;
        bool found = false, hasS = false, hasB = false;
        int sm = 0, bg = 0;
        while (c) {
            cnt++;
            if (q[i] == c->d) {
                found = true;
                break;
            }
            if (q[i] < c->d) {
                hasB = true;
                bg = c->d;
                c = c->l;
            } else {
                hasS = true;
                sm = c->d;
                c = c->r;
            }
        }
        cout << q[i] << ": ";
        if (found) {
            cout << "Found, " << cnt << " compared." << endl;
        } else {
            cout << "Not found, " << cnt << " compared, smaller ";
            if (hasS) cout << sm; else cout << "None";
            cout << ", bigger ";
            if (hasB) cout << bg; else cout << "None";
            cout << "." << endl;
        }
    }
    return 0;
}
