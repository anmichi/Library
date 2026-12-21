#pragma once
#include <bits/stdc++.h>

#include "ds/sparsetable.hpp"
using namespace std;
struct lca_tree {
    int n;
    vector<int> in, ord, depth;
    sparsetable<int, [](int a, int b) { return min(a, b); }> st;
    lca_tree() = default;
    lca_tree(const vector<vector<int>>& g, int root = 0) : n((int)g.size()), in(n), depth(n, n) {
        depth[root] = 0;
        function<void(int, int)> dfs = [&](int v, int p) {
            in[v] = (int)ord.size();
            ord.push_back(v);
            for (int u : g[v]) {
                if (u == p) continue;
                depth[u] = depth[v] + 1;
                dfs(u, v);
                ord.push_back(v);
            }
        };
        dfs(root, -1);
        vector<int> vec((int)ord.size());
        for (int i = 0; i < (int)ord.size(); i++) {
            vec[i] = in[ord[i]];
        }
        st = vec;
    }
    int lca(int u, int v) {
        if (in[u] > in[v]) swap(u, v);
        if (u == v) return u;
        return ord[st.query(in[u], in[v])];
    }
    int dist(int u, int v) {
        int l = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[l];
    }
};
