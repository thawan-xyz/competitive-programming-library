// Steiner Tree: min cost tree connecting the terminals 0, ..., k - 1
// Time: O(3^K V + 2^K E log V) | Space: O(2^K V)
// Note: undirected, weights >= 0
// Note: steiner[mask][i] = min cost of a tree with mask and vertex i
vector<vector<int>> steiner_tree(int k, vector<vector<pair<int, int>>> &g) {
    const int inf = 1e18;
    int n = g.size();
    vector<vector<int>> steiner(1 << k, vector<int>(n, inf));
    for (int i = 0; i < n; ++i) steiner[0][i] = 0;
    for (int i = 0; i < k; ++i) steiner[1 << i][i] = 0;
    for (int mask = 1; mask < (1 << k); ++mask) {
        vector<int> &d = steiner[mask];
        for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) {
            for (int i = 0; i < n; ++i) {
                d[i] = min(d[i], steiner[sub][i] + steiner[mask ^ sub][i]);
            }
        }
        priority_queue<pair<int, int>> q;
        for (int i = 0; i < n; ++i) if (d[i] != inf) q.push({-d[i], i});
        while (q.size()) {
            auto [x, a] = q.top();
            q.pop();
            if (-x > d[a]) continue;
            for (auto [b, w] : g[a]) if (d[a] + w < d[b]) {
                d[b] = d[a] + w, q.push({-d[b], b});
            }
        }
    }
    return steiner;
}
