// Steiner Tree: min tree with terminals 0..k-1 | O(3^k n + 2^k m log n)
// Note: dp[mask][a] = min tree with a and terminals in mask | S(2^k n)
// Warn: undirected, weights >= 0
vector<vector<int>> steiner_tree(int k, const vector<vector<pair<int, int>>> &g) {
    const int inf = 1e18;
    int n = g.size();
    vector<vector<int>> dp(1 << k, vector<int>(n, inf));
    for (int a = 0; a < n; ++a) dp[0][a] = 0;
    for (int i = 0; i < k; ++i) dp[1 << i][i] = 0;
    for (int mask = 1; mask < (1 << k); ++mask) {
        vector<int> &d = dp[mask];
        for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask) {
            for (int a = 0; a < n; ++a) {
                d[a] = min(d[a], dp[sub][a] + dp[mask ^ sub][a]);
            }
        }
        priority_queue<pair<int, int>> q;
        for (int a = 0; a < n; ++a) if (d[a] != inf) q.push({-d[a], a});
        while (q.size()) {
            auto [x, a] = q.top();
            q.pop();
            if (-x > d[a]) continue;
            for (auto [b, w] : g[a]) {
                if (d[a] + w >= d[b]) continue;
                d[b] = d[a] + w, q.push({-d[b], b});
            }
        }
    }
    return dp;
}
