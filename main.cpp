#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <climits>
#include <algorithm>

using namespace std;

int main() {

    int n;
    cin >> n;
    vector<vector<int>> cap(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> cap[i][j];
        }
    }

    vector<vector<int>> residual = cap;

    const int source = 0;          // исток – первая вершина
    const int sink = n - 1;        // сток – последняя вершина
    int max_flow = 0;

    // ------------------------------------------------------------
    // Основной цикл алгоритма Форда-Фалкерсона
    // ------------------------------------------------------------
    while (true) {
        // ----- ЭТАП 1: поиск увеличивающего пути (DFS) -----
        vector<int> parent(n, -1);
        stack<int> stk;
        stk.push(source);
        parent[source] = source;
        bool path_found = false;

        while (!stk.empty() && !path_found) {
            int u = stk.top();
            stk.pop();
            for (int v = 0; v < n; ++v) {
                if (parent[v] == -1 && residual[u][v] > 0) {
                    parent[v] = u;
                    if (v == sink) {
                        path_found = true;
                        break;
                    }
                    stk.push(v);
                }
            }
        }
        if (!path_found) break;

        // ----- ЭТАП 1 (продолжение): определение минимальной пропускной способности на пути -----
        int flow = INT_MAX;
        int v = sink;
        while (v != source) {
            int u = parent[v];
            flow = min(flow, residual[u][v]);
            v = u;
        }

        // ----- ЭТАП 2: пересчёт остаточных пропускных способностей и обратных дуг -----
        v = sink;
        while (v != source) {
            int u = parent[v];
            residual[u][v] -= flow;
            residual[v][u] += flow;
            v = u;
        }

        max_flow += flow;
    }

    // ------------------------------------------------------------
    // ЭТАП 3: определение множества S – вершин, достижимых из источника в остаточной сети
    // ------------------------------------------------------------
    vector<bool> reachable(n, false);
    stack<int> stk;
    stk.push(source);
    reachable[source] = true;
    while (!stk.empty()) {
        int u = stk.top();
        stk.pop();
        for (int v = 0; v < n; ++v) {
            if (!reachable[v] && residual[u][v] > 0) {
                reachable[v] = true;
                stk.push(v);
            }
        }
    }

    // ------------------------------------------------------------
    // ЭТАП 4: определение дуг минимального разреза и его величины
    // ------------------------------------------------------------
    vector<pair<int, int>> min_cut_edges;
    int min_cut_value = 0;
    for (int u = 0; u < n; ++u) {
        if (!reachable[u]) continue;          // u не в S
        for (int v = 0; v < n; ++v) {
            if (!reachable[v] && cap[u][v] > 0) {
                min_cut_edges.push_back({u, v});
                min_cut_value += cap[u][v];
            }
        }
    }

    cout << "Maximum flow: " << max_flow << endl;
    cout << "Minimum cut edges:" << endl;
    for (auto &edge : min_cut_edges) {
        cout << edge.first << " -> " << edge.second << endl;
    }

    return 0;
}