// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/static_range_mode_query
#include "mo_rollback.hpp"
#define all(v) (v).begin(), (v).end()
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    auto xx = a;
    sort(all(xx));
    xx.erase(unique(all(xx)), xx.end());
    for (int i = 0; i < n; i++) a[i] = lower_bound(all(xx), a[i]) - xx.begin();
    MoRollback mo(n);
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        mo.add(l, r);
    }
    using P = pair<int, int>;
    vector<P> ans(q);
    P res{0, -1};
    vector<int> cnt(xx.size());
    vector<int> history;
    P memo_res{0, -1};
    auto add = [&](int i) {
        history.push_back(a[i]);
        cnt[a[i]]++;
        res = max(res, P{cnt[a[i]], a[i]});
    };
    auto snapshot = [&]() {
        history.clear();
        memo_res = res;
    };
    auto rollback = [&]() {
        while (history.size()) {
            cnt[history.back()]--;
            history.pop_back();
        }
        res = memo_res;
    };
    auto clear = [&]() {
        res = memo_res = {0, -1};
        cnt.assign(xx.size(), 0);
        history.clear();
    };
    auto answer = [&](int i) { ans[i] = res; };
    mo.build(add, snapshot, rollback, clear, answer);
    for (int i = 0; i < q; i++) cout << xx[ans[i].second] << " " << ans[i].first << "\n";
}