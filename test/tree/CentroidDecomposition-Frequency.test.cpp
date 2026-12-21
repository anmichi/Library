// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/frequency_table_of_tree_distance
#include "atcoder/convolution"
#include "tree/centroid_decomposition.hpp"
#define all(v) v.begin(), v.end()
int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    CentroidDecomposition cd(g);
    vector<long long> res(n);
    for (int c = 0; c < n; c++) {
        auto [vs, par] = cd.get_component(c);
        vector<int> dist(vs.size()), side(vs.size(), -1);
        vector<vector<long long>> cnts(count(all(par), 0));
        for (int k = 1; k < (int)vs.size(); k++) {
            int p = par[k];
            dist[k] = dist[p] + 1;
            side[k] = p == 0 ? k - 1 : side[p];
            auto& cnt = cnts[side[k]];
            if ((int)cnt.size() <= dist[k]) cnt.resize(dist[k] + 1);
            cnt[dist[k]]++;
        }
        sort(all(cnts), [](const auto& a, const auto& b) { return a.size() < b.size(); });
        vector<long long> sum = {1};
        for (auto& cnt : cnts) {
            auto prod = atcoder::convolution_ll(sum, cnt);
            for (int i = 0; i < int(prod.size()); i++) res[i] += prod[i];
            sum.resize(cnt.size());
            for (int i = 0; i < int(cnt.size()); i++) sum[i] += cnt[i];
        }
    }
    for (int i = 1; i < n; i++) cout << res[i] << " ";
    cout << endl;
}
