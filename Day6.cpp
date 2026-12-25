#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

vector<int> g[100000];

void unir(int a, int b) {
    for (int i = 0; i < g[a].size(); i++) {
        if (g[a][i] == b) return;
    }
    g[a].push_back(b);
    g[b].push_back(a);
}

vector<int> bfs(int ini) {
    vector<int> d(100000, -1);
    queue<int> q;
    d[ini] = 0;
    q.push(ini);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = 0; i < g[u].size(); i++) {
            int v = g[u][i];
            if (d[v] == -1) {
                d[v] = d[u] + 1;
                q.push(v);
            }
        }
    }
    return d;
}

int main() {
    ifstream f("input.txt");
    string s;
    while (getline(f, s)) {
        stringstream ss(s);
        int a, b;
        char c;
        ss >> a;
        while (ss >> c >> b) {
            unir(a, b);
        }
    }

    int total = 0, e1 = 0, e2 = 0;
    for (int i = 0; i < 100000; i++) {
        if (g[i].size() > 0) total++;
        if (g[i].size() == 2) e1 = i;
    }

    int n = 1;
    while (n * n < total) n++;

    vector<int> d1 = bfs(e1);
    for (int i = 0; i < 100000; i++) {
        if (g[i].size() == 2 && d1[i] == n - 1) e2 = i;
    }
    vector<int> d2 = bfs(e2);

    int ids[4] = {1, 2, 3, 2026};
    int x[4], y[4];
    for (int i = 0; i < 4; i++) {
        int k = ids[i];
        x[i] = (d1[k] - d2[k] + n - 1) / 2;
        y[i] = (d1[k] + d2[k] - n + 1) / 2;
    }

    int rx[3] = {47, 29, 56};
    int ry[3] = {30, 59, 35};

    for (int cambio = 0; cambio < 2; cambio++) {
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sy = -1; sy <= 1; sy += 2) {
                int nx[4], ny[4];
                for (int i = 0; i < 4; i++) {
                    if (cambio == 0) {
                        nx[i] = sx * x[i];
                        ny[i] = sy * y[i];
                    } else {
                        nx[i] = sx * y[i];
                        ny[i] = sy * x[i];
                    }
                }

                int dx = rx[0] - nx[0];
                int dy = ry[0] - ny[0];

                if (nx[1] + dx == rx[1] && ny[1] + dy == ry[1] &&
                    nx[2] + dx == rx[2] && ny[2] + dy == ry[2]) {
                    cout << nx[3] + dx << "," << ny[3] + dy << endl;
                }
            }
        }
    }

    return 0;
}
