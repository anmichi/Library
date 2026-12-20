#pragma once
#include <bits/stdc++.h>
using namespace std;
template <class T>
vector<pair<pair<T, T>, T>> quotient_range(T n) {
    //[l,r]:quotient=z
    //[l,r]:increasing
    // z:decreasing
    // z=0 is not included!!!
    vector<pair<pair<T, T>, T>> ret;
    for (T l = 1; l <= n;) {
        T q = n / l, r = n / q;
        ret.push_back({{l, r}, q});
        if (r == n) break;
        l = r + 1;
    }
    return ret;
}
template <class T>
vector<pair<pair<T, T>, T>> quotient_range_ceil(T n) {
    if (n <= 0) return {};
    const T inf = numeric_limits<T>::max();
    auto ret = quotient_range(T(n - 1));
    for (auto& [rng, q] : ret) {
        rng.second++;
        q++;
    }
    ret.push_back({{n, inf}, 1});
    return ret;
}