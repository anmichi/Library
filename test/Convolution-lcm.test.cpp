// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/lcm_convolution
#include <atcoder/modint>
#include "convolution_gcdlcm.hpp"
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    cin >> n;
    vector<atcoder::modint998244353> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        a[i] = x;
    }
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        b[i] = x;
    }
    auto c = lcm_convolution(a, b);
    for (int i = 1; i <= n; i++) cout << c[i].val() << " ";
    cout << '\n';
}