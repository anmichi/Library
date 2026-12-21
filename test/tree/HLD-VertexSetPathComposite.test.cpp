// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/vertex_set_path_composite
#include "atcoder/segtree"
#include "tree/hld.hpp"
constexpr int mod = 998244353;
struct S {
    long long a, b;
};
S op(S a, S b) { return S{a.a * b.a % mod, (a.b * b.a + b.b) % mod}; }
S op_down(S a, S b) { return S{a.a * b.a % mod, (a.b * b.a + b.b) % mod}; }
S op_up(S a, S b) { return S{b.a * a.a % mod, (b.b * a.a + a.b) % mod}; }
S e() { return S{1, 0}; }
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    vector<S> a(n);
    for (int i = 0; i < n; i++) cin >> a[i].a >> a[i].b;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    HLD hld(g);
    atcoder::segtree<S, op_down, e> down(n);
    atcoder::segtree<S, op_up, e> up(n);
    for (int i = 0; i < n; i++) {
        down.set(hld.in[i], a[i]);
        up.set(hld.in[i], a[i]);
    }
    while (q--) {
        int type;
        cin >> type;
        if (type == 0) {
            int p;
            long long c, d;
            cin >> p >> c >> d;
            down.set(hld.in[p], S{c, d});
            up.set(hld.in[p], S{c, d});
        } else {
            int u, v;
            long long x;
            cin >> u >> v >> x;
            S res = e();
            hld.path_noncommutative_query(u, v, true, [&](int l, int r) {
                if (l <= r)
                    res = op_down(res, down.prod(l, r));
                else
                    res = op_up(up.prod(r, l), res);
            });
            cout << (res.a * x + res.b) % mod << endl;
        }
    }
}
