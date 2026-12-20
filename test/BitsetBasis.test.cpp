// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2
#include "bitset_basis.hpp"
int main() {
    cin.tie(0)->sync_with_stdio(false);
    int n, m;
    cin >> n >> m;
    vector<bitset<4097>> a(n);
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) a[i][j] = s[j] - '0';
    }
    string b;
    cin >> b;
    BitsetBasis<4097> bb;
    for (int i = 0; i < n; i++) {
        a[i][m] = b[i] - '0';
        bb.add(a[i]);
    }
    if (bb.pivots[m]) {
        cout << -1 << '\n';
        return 0;
    }
    vector<int> piv, fr;
    for (int j = 0; j < m; j++) (bb.pivots[j] ? piv : fr).push_back(j);
    string c(m, '0');
    for (int p : piv) c[p] = '0' + bb.row_of(p)[m];
    cout << fr.size() << '\n';
    cout << c << '\n';
   for (int f : fr) {
        string d(m, '0');
        d[f] = '1';
        for (int p : piv) d[p] = '0' + bb.row_of(p)[f];
        cout << d << '\n';
    }
}
