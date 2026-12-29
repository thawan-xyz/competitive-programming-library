// Bellman-Ford: d[v] = dist(s, v), or {} on a negative cycle O(n m)
// Note: e has {a, b, w} | d[v] = 1e18 if unreachable from s
vector<int> bellman_ford(int s, int n, vector<array<int, 3>> &e) {
    const int inf = 1e18;
    vector<int> d(n, inf);
    d[s] = 0;
    for (int i = 1; i < n; ++i) {
        bool chd = false;
        for (auto [a, b, w] : e) if (d[a] != inf and d[a] + w < d[b]) {
            d[b] = d[a] + w;
            chd = true;
        }
        if (not chd) break;
    }
    for (auto [a, b, w] : e) {
        if (d[a] != inf and d[a] + w < d[b]) return {};
    }
    return d;
}
