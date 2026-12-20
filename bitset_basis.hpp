#pragma once
#include <bits/stdc++.h>
using namespace std;
template <int N>
struct BitsetBasis {
    using B = bitset<N>;
    vector<B> rows;
    vector<int> row_id;
    B pivots;

    BitsetBasis() : row_id(N, -1) {}

    const B& row_of(int p) const { return rows[row_id[p]]; }

    B reduce(B v) const {
        B w = v & pivots;
        for (size_t p = w._Find_first(); p < N; p = w._Find_next(p)) v ^= rows[row_id[p]];
        return v;
    }
    bool add(B v) {
        v = reduce(v);
        if (v.none()) return false;
        int p = v._Find_first();
        for (auto& r : rows)
            if (r[p]) r ^= v;
        row_id[p] = rows.size();
        rows.push_back(v);
        pivots[p] = 1;
        return true;
    }
};