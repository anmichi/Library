// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind
#include "fps/series.hpp"

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    using mint = atcoder::modint998244353;
    int n;
    cin >> n;
    Binomial<mint> bin(n);
    auto f = stirling_second(n, bin);
    for (auto x : f) cout << x.val() << " ";
    cout << endl;
}
