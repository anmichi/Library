#pragma once
#include <bits/stdc++.h>
using namespace std;
// 全方位木DP : 全ての頂点 r について「r を根としたときの木DPの値」を O(N) で求める
//
// S                 : 部分木の値
// e                 : merge の単位元
// merge(a, b)       : 兄弟の部分木の値をまとめる (可換モノイド)
// put_edge(x, i, c) : 子 c を根とする部分木の値 x を、辺 i を通して親から見た値にする
// put_vertex(x, v)  : v の子たちを merge した値 x に v 自身を加え、v を根とする部分木の値にする
//
// 戻り値 res[r] = put_vertex(merge(put_edge(sub(c), i, c) : r の隣接頂点 c), r)
//   sub(c) は r を根としたときの c の部分木の値, i は辺 r - c の番号 (edges の添字)
template <class S, class Merge, class PutEdge, class PutVertex>
vector<S> rerooting(int n, const vector<pair<int, int>>& edges, S e, Merge merge, PutEdge put_edge,
                    PutVertex put_vertex) {
    vector<vector<pair<int, int>>> g(n);  // {隣接頂点, 辺番号}
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [u, v] = edges[i];
        g[u].emplace_back(v, i);
        g[v].emplace_back(u, i);
    }
    // 頂点 0 を根として BFS 順と親を求める
    vector<int> ord{0}, par(n, -1), par_edge(n, -1);
    ord.reserve(n);
    for (int k = 0; k < (int)ord.size(); k++) {
        int v = ord[k];
        for (auto [u, i] : g[v]) {
            if (u == par[v]) continue;
            par[u] = v, par_edge[u] = i;
            ord.push_back(u);
        }
    }
    // down[v] : 頂点 0 を根としたときの v の部分木の値
    vector<S> down(n);
    for (int k = n - 1; k >= 0; k--) {
        int v = ord[k];
        S x = e;
        for (auto [u, i] : g[v]) {
            if (u != par[v]) x = merge(x, put_edge(down[u], i, u));
        }
        down[v] = put_vertex(x, v);
    }
    // up[v] : 辺 v - par[v] を切ったときの par[v] 側の木を par[v] を根として見た値
    vector<S> up(n), res(n), c, suf;
    for (int v : ord) {
        int d = g[v].size();
        // c[j] : j 番目の隣接頂点からの寄与, suf[j] : c[j..d) の merge
        c.resize(d);
        suf.assign(d + 1, e);
        for (int j = 0; j < d; j++) {
            auto [u, i] = g[v][j];
            c[j] = put_edge(u == par[v] ? up[v] : down[u], i, u);
        }
        for (int j = d - 1; j >= 0; j--) suf[j] = merge(c[j], suf[j + 1]);
        res[v] = put_vertex(suf[0], v);
        S pre = e;  // c[0..j) の merge
        for (int j = 0; j < d; j++) {
            auto [u, i] = g[v][j];
            if (u != par[v]) up[u] = put_vertex(merge(pre, suf[j + 1]), v);
            pre = merge(pre, c[j]);
        }
    }
    return res;
}
