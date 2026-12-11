#include <iostream>
#include <vector>
using namespace std;

int L[100], R[100], P[100];
bool has[100];

void query(int e) {
    vector<int> chain;
    for (int x = e; x != 0; x = P[x]) chain.push_back(x);
    cout << "For " << e << ": chain ";
    for (int i = (int)chain.size() - 1; i >= 0; i--) cout << chain[i] << " ";
    int p = P[e];
    int col = 0;
    if (p != 0) col = (L[p] == e) ? R[p] : L[p];
    cout << ", colleague ";
    if (col == 0) cout << "None"; else cout << col;
    cout << endl;
}

int main() {
    int pm[] = {1, 1, 2, 2, 3, 5, 6, 6, 8};
    int ce[] = {2, 3, 4, 5, 6, 7, 8, 9, 10};
    char sd[] = {'L', 'R', 'L', 'R', 'R', 'L', 'L', 'R', 'L'};
    int m = 9;
    for (int i = 0; i < m; i++) {
        if (sd[i] == 'L') L[pm[i]] = ce[i];
        else R[pm[i]] = ce[i];
        P[ce[i]] = pm[i];
        has[pm[i]] = has[ce[i]] = true;
    }

    vector<int> cur;
    cur.push_back(1);
    int level = 0;
    while (!cur.empty()) {
        cout << "Level " << level << ": ";
        vector<int> nxt;
        for (size_t i = 0; i < cur.size(); i++) {
            cout << cur[i] << " ";
            if (L[cur[i]]) nxt.push_back(L[cur[i]]);
            if (R[cur[i]]) nxt.push_back(R[cur[i]]);
        }
        cout << endl;
        cur = nxt;
        level++;
    }
    cout << "Height " << level - 1 << endl;

    cout << "No one under them: ";
    for (int i = 1; i < 100; i++)
        if (has[i] && !L[i] && !R[i]) cout << i << " ";
    cout << endl;

    query(10);
    query(5);
    return 0;
}
