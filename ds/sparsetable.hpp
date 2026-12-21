#pragma once
#include <bits/stdc++.h>
using namespace std;
template <class T, auto op>
struct sparsetable {
    vector<vector<T>> table;
    sparsetable() = default;
    sparsetable(vector<T>& a) {
        int n = a.size();
        int len = bit_width(unsigned(n));
        table.resize(len, a);
        for (int i = 1; i < len; i++) {
            for (int j = 0; j + (1 << i) <= n; j++) {
                table[i][j] = op(table[i - 1][j], table[i - 1][j + (1 << (i - 1))]);
            }
        }
    }
    T query(int l, int r) {
        assert(l < r);
        int len = bit_width(unsigned(r - l)) - 1;
        return op(table[len][l], table[len][r - (1 << len)]);
    }
};
template <class T, auto op>
struct disjointsparsetable {
    vector<vector<T>> table;
    disjointsparsetable() = default;
    disjointsparsetable(vector<T>& a) {
        int n = a.size();
        int len = bit_width(unsigned(n));
        table.resize(len, a);
        for (int i = 0; i < len; i++) {
            int w = 1 << i;
            for (int j = 0; j + w < n; j += w * 2) {
                int t = j + w, r = min(j + w + w, n);
                for (int k = t - 2; k >= j; k--) table[i][k] = op(a[k], table[i][k + 1]);
                for (int k = t + 1; k < r; k++) table[i][k] = op(table[i][k - 1], a[k]);
            }
        }
    }
    T query(int l, int r) {
        assert(l < r);
        r--;
        if (l == r) return table[0][l];
        int len = bit_width(unsigned(l ^ r)) - 1;
        return op(table[len][l], table[len][r]);
    };
};