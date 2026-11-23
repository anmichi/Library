#pragma once
#include <bits/stdc++.h>
using namespace std;
#include "unionfind.hpp"
// f(k, comp) : comp[v] は頂点 v の連結成分番号 (0..k-1)
//   near[c] = {w, d} (成分 c から出る最小の辺の重み w と行き先の成分 d, 無ければ d < 0)
//   を k 要素並べた vector<pair<T, int>> を返す
// 戻り値 : 最小全域森の辺の重み (非連結なら n - 1 本未満)
template <class T, class F>
vector<T> boruvka(int n, F f) {
    vector<T> es;
    vector<int> comp(n);
    iota(comp.begin(), comp.end(), 0);
    int k = n;
    while (k > 1) {
        auto near = f(k, as_const(comp));
        UnionFind uf(k);
        int nk = k;
        for (int c = 0; c < k; c++) {
            auto [w, d] = near[c];
            if (d < 0) continue;
            assert(c != d);
            if (uf.unite(c, d)) es.push_back(w), nk--;
        }
        if (k == nk) break;
        vector<int> id(k, -1);
        int cnt = 0;
        for (int& c : comp) {
            int r = uf.find(c);
            if (id[r] < 0) id[r] = cnt++;
            c = id[r];
        }
        k = nk;
    }
    return es;
}
