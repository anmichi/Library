// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/minimum_spanning_tree
#include "boruvka.hpp"
inline bool chmin(auto& a, const auto& b) { return a > b ? a = b, 1 : 0; }
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n, m;
    cin >> n >> m;
    using ll = long long;
    vector<tuple<int, int, pair<ll, int>>> es(m);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        es[i] = {u, v, {w, i}};
    }
    using T = pair<ll, int>;
    auto res = boruvka<T>(n, [&](int k, const vector<int>& comp) {
        vector<pair<T, int>> near(k, {{LLONG_MAX, -1}, -1});
        for (auto [u, v, w] : es) {
            int cu = comp[u], cv = comp[v];
            if (cu == cv) continue;
            chmin(near[cu], pair{w, cv});
            chmin(near[cv], pair{w, cu});
        }
        return near;
    });
    ll cost = 0;
    for (auto [w, i] : res) cost += w;
    cout << cost << '\n';
    for (auto [w, i] : res) cout << i << " ";
    cout << '\n';
}
