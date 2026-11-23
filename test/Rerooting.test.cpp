// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/tree_path_composite_sum
#include "tree/rerooting.hpp"

#include <atcoder/modint>
using mint = atcoder::modint998244353;
struct S {
    mint sum;
    int cnt;
};
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    vector<mint> a(n), b(n - 1), c(n - 1);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        a[i] = x;
    }
    vector<pair<int, int>> edges(n - 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> edges[i].first >> edges[i].second >> x >> y;
        b[i] = x, c[i] = y;
    }
    auto merge = [&](S x, S y) { return S{x.sum + y.sum, x.cnt + y.cnt}; };
    auto put_edge = [&](S x, int i, int) { return S{b[i] * x.sum + c[i] * x.cnt, x.cnt}; };
    auto put_vertex = [&](S x, int v) { return S{x.sum + a[v], x.cnt + 1}; };
    auto res = rerooting(n, edges, S{0, 0}, merge, put_edge, put_vertex);
    for (int i = 0; i < n; i++) cout << res[i].sum.val() << (i == n - 1 ? "\n" : " ");
}
