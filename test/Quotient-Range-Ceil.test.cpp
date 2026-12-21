// competitive-verifier: STANDALONE
#include "quotient_range.hpp"
set<int> enum_ceil(int n) {
    set<int> st;
    for (int i = 1; i <= n; i++) {
        st.insert((n + i - 1) / i);
    }
    return st;
}
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    for (int i = 1; i <= 10000; i++) {
        auto qr = quotient_range_ceil(i);
        set<int> st;
        for (auto [rng, z] : qr) st.insert(z);
        assert(st == enum_ceil(i));
    }
    cerr << "quotients ok" << endl;
    for (int i = 1; i <= 10000; i++) {
        auto qr = quotient_range_ceil(i);
        for (int j = 0; j < (int)qr.size() - 1; j++) {
            assert(qr[j].first.second == qr[j + 1].first.first);
            assert(qr[j].second > qr[j + 1].second);
        }
        assert(qr[0].first.first == 1);
        assert(qr.back().first.second == numeric_limits<int>::max());
    }
    cerr << "coverage ok" << endl;
}