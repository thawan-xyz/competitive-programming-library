// Johnson: d[i][j] = dist(i, j), {} on a negative cycle | O(n m log n)
// Warn: needs spfa and dijkstra(s, g), both with inf = 1e18
vector<vector<int>> johnson(vector<vector<pair<int, int>>> g) {
    const int inf = 1e18;
    int n = g.size();
    g.emplace_back();
    for (int i = 0; i < n; ++i) g[n].emplace_back(i, 0);
    vector<int> h = spfa(n, g);
    if (h.empty()) return {};
    g.pop_back();
    for (int i = 0; i < n; ++i) {
        for (auto &[j, w] : g[i]) w += h[i] - h[j];
    }
    vector<vector<int>> d(n);
    for (int i = 0; i < n; ++i) {
        d[i] = dijkstra(i, g);
        for (int j = 0; j < n; ++j) {
            if (d[i][j] != inf) d[i][j] -= h[i] - h[j];
        }
    }
    return d;
}
