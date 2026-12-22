// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/two_edge_connected_components
#include "graph/two_edge_connected_components.hpp"
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    TwoEdgeConnectedComponents G(g);
    auto components = G.components();
    cout << components.size() << '\n';
    for (auto vec : components) {
        cout << vec.size();
        for (auto v : vec) cout << " " << v;
        cout << "\n";
    }
}