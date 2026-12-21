// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/jump_on_tree
#include "tree/hld.hpp"
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    HLD hld(g);
    while (q--) {
        int u, v, d;
        cin >> u >> v >> d;
        cout << hld.jump(u, v, d) << "\n";
    }
}
