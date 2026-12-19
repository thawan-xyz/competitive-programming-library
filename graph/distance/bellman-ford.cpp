// Bellman-Ford: d[v] = dist(s, v), or {} on a negative cycle | O(n m)
// Warn: e has {a, b, w} | d[v] = 1e18 if unreachable from s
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

// SPFA: d[v] = dist(s, v), or {} on a negative cycle | O(n m)
// Warn: g[a] has {b, w} | d[v] = 1e18 if unreachable from s
vector<int> spfa(int s, vector<vector<pair<int, int>>> &g) {
    const int inf = 1e18;
    int n = g.size();
    vector<int> d(n, inf), c(n);
    vector<bool> in(n);
    queue<int> q;
    d[s] = 0;
    in[s] = true;
    q.push(s);
    while (q.size()) {
        int a = q.front(); q.pop();
        in[a] = false;
        for (auto [b, w] : g[a]) if (d[a] + w < d[b]) {
            d[b] = d[a] + w;
            if (not in[b]) {
                c[b] += 1;
                if (c[b] >= n) return {};
                in[b] = true;
                q.push(b);
            }
        }
    }
    return d;
}
