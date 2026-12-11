#include <iostream>
#include <vector>
using namespace std;

int L[100], R[100];
int coin[100];
int routes = 0, best = -1000000;
vector<int> path, bestPath;

void dfs(int u, int sum) {
    path.push_back(u);
    sum += coin[u];
    if (!L[u] && !R[u]) {
        routes++;
        if (sum > best) {
            best = sum;
            bestPath = path;
        }
    } else {
        if (L[u]) dfs(L[u], sum);
        if (R[u]) dfs(R[u], sum);
    }
    path.pop_back();
}

int main() {
    int pm[] = {1, 1, 2, 2, 3, 5, 6, 6, 8};
    int ce[] = {2, 3, 4, 5, 6, 7, 8, 9, 10};
    char sd[] = {'L', 'R', 'L', 'R', 'R', 'L', 'L', 'R', 'L'};
    for (int i = 0; i < 9; i++) {
        if (sd[i] == 'L') L[pm[i]] = ce[i];
        else R[pm[i]] = ce[i];
    }
    int c[] = {0, 5, -3, 4, 6, 2, -2, 9, 3, 1, -1};
    for (int i = 1; i <= 10; i++) coin[i] = c[i];

    dfs(1, 0);

    cout << routes << " routes, Best route: ";
    for (size_t i = 0; i < bestPath.size(); i++) cout << bestPath[i] << " ";
    cout << "with " << best << " coins" << endl;
    return 0;
}
