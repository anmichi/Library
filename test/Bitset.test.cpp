// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/matrix_product_mod_2
#include "bitset.hpp"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int mod = 998244353;
BitSet<4096> a[4096], b[4096], c[4096];
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) a[i].set(j, s[j] - '0');
    }
    for (int i = 0; i < m; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < k; j++) b[j].set(i, s[j] - '0');
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) { cout << ((a[i] & b[j]).count() & 1); }
        cout << endl;
    }
}