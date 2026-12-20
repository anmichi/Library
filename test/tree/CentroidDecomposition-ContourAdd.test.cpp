// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/vertex_get_range_contour_add_on_tree
#include "tree/centroid_decomposition.hpp"
#include "atcoder/fenwicktree"
using ll = long long;
#define rep(i, n) for (int i = 0; i < n; i++)
#define all(v) v.begin(), v.end()
void solve() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    rep(i, n) cin >> a[i];
    vector<vector<int>> g(n);
    rep(i, n - 1) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    CentroidDecomposition cd(g);
    vector<atcoder::fenwick_tree<ll>> bit(n);
    vector<atcoder::fenwick_tree<ll>> sub(n);
    vector<vector<int>> dep(n);  // from each centroid
    rep(i, n) dep[i].resize(cd.level[i] + 1);
    for (int c = 0; c < n; c++) {
        auto [vs, par] = cd.get_component(c);
        int lv = cd.level[c];
        rep(i, vs.size()) {
            if (par[i] != -1) dep[vs[i]][lv] = dep[vs[par[i]]][lv] + 1;
        }
    }
    vector<int> sz(n), sz_sub(n);
    for (int c = 0; c < n; c++) {
        auto [vs, par] = cd.get_component(c);
        int lv = cd.level[c];
        {
            for (int v : vs) sz[c] = max(sz[c], dep[v][lv] + 1);
            bit[c] = atcoder::fenwick_tree<ll>(sz[c] + 1);
        }
        if (lv > 0) {
            for (int v : vs) sz_sub[c] = max(sz_sub[c], dep[v][lv - 1] + 1);
            sub[c] = atcoder::fenwick_tree<ll>(sz_sub[c] + 1);
        }
    }
    while (q--) {
        int t, p;
        cin >> t >> p;
        if (t == 0) {
            int l, r;
            ll x;
            cin >> l >> r >> x;
            int c = p, pre = -1;
            while (c != -1) {
                int L = l - dep[p][cd.level[c]];
                int R = r - dep[p][cd.level[c]];
                bit[c].add(clamp(L, 0, sz[c]), x);
                bit[c].add(clamp(R, 0, sz[c]), -x);
                if (pre != -1) {
                    sub[pre].add(clamp(L, 0, sz_sub[pre]), x);
                    sub[pre].add(clamp(R, 0, sz_sub[pre]), -x);
                }
                pre = c;
                c = cd.par[c];
                if (c == -1) break;
            }

        } else {
            int c = p, lv = cd.level[c];
            ll ans = a[p];
            while (c != -1) {
                ans += bit[c].sum(0, dep[p][lv] + 1);
                if (lv > 0) ans -= sub[c].sum(0, dep[p][lv - 1] + 1);
                c = cd.par[c], lv--;
            }
            cout << ans << '\n';
        }
    }
}
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    /*int t;
    cin >> t;
    while (t--)*/
    solve();
}
