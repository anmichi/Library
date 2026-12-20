#pragma once
#include <bits/stdc++.h>
using namespace std;
template <class G>
struct CentroidDecomposition {
    int n;
    const G& g;
    vector<int> level, par;
    CentroidDecomposition(const G& g) : n(g.size()), g(g), level(n, INT_MAX), par(n, -1) {
        if (n) build(0, -1, 0);
    }
    struct component {
        vector<int> vs, par;
    };
    component get_component(int c) const { return bfs(c, level[c]); }

   private:
    component bfs(int root, int lv) const {
        component res{{root}, {-1}};
        for (int k = 0; k < (int)res.vs.size(); k++) {
            int v = res.vs[k], p = res.par[k] == -1 ? -1 : res.vs[res.par[k]];
            for (int to : g[v]) {
                if (level[to] > lv && to != p) {
                    res.vs.push_back(to);
                    res.par.push_back(k);
                }
            }
        }
        return res;
    }
    int find_centroid(int root, int lv) const {
        auto [vs, par] = bfs(root, lv);
        int m = vs.size();
        vector<int> sz(m, 1);
        for (int k = m - 1; k > 0; k--) {
            if (sz[k] > m / 2) return vs[k];
            sz[par[k]] += sz[k];
        }
        return root;
    }
    void build(int root, int p, int lv) {
        int c = find_centroid(root, lv - 1);
        par[c] = p;
        level[c] = lv;
        for (int to : g[c]) {
            if (level[to] > lv) build(to, c, lv + 1);
        }
    }
};
