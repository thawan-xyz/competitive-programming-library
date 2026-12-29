// Johnson: d[i][j] = dist(i, j), {} on a negative cycle O(n m log n)
vector<vector<int>> johnson(vector<vector<pair<int, int>>> g) {
    const int inf = 1e18;
    int n = g.size();
    vector<array<int, 3>> e;
    for (int i = 0; i < n; ++i) {
        e.push_back({n, i, 0});
        for (auto [j, w] : g[i]) e.push_back({i, j, w});
    }
    vector<int> h = bellman_ford(n, n + 1, e);
    if (h.empty()) return {};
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
