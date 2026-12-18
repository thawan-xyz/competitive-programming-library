// Hierholzer: walks from s using every edge exactly once
// Time: O(V + E) | Space: O(V + E)
// Note: g[a] has {b, id}, ids from 0, undirected edges in both lists
// Note: returns the vertices of the walk, or {} if it misses an edge
vector<int> hierholzer(vector<vector<pair<int, int>>> &g, int s) {
    int m = 0;
    for (auto &v : g) for (auto [b, id] : v) m = max(m, id + 1);
    vector<bool> used(m);
    vector<int> edge(g.size()), path, dfs = {s};
    while (dfs.size()) {
        int a = dfs.back();
        if (edge[a] == g[a].size()) {
            path.push_back(a), dfs.pop_back();
            continue;
        }
        auto [b, id] = g[a][edge[a]++];
        if (not used[id]) used[id] = true, dfs.push_back(b);
    }
    if (path.size() != m + 1) return {};
    reverse(path.begin(), path.end());
    return path;
}

// Eulerian Path: uses every edge exactly once, from s to t
// Time: O(V + E) | Space: O(V + E) | needs hierholzer
// Note: s or t = -1 means any | undirected if every id appears twice
vector<int> eulerian_path(vector<vector<pair<int, int>>> &g, int s = -1, int t = -1) {
    int n = g.size(), first = 0, m = 0, k = 0;
    vector<int> d(n), odd;
    for (auto &v : g) for (auto [b, id] : v) m = max(m, id + 1), k++;
    bool undirected = k == 2 * m;
    for (int a = 0; a < n; ++a) for (auto [b, id] : g[a]) {
        if (undirected) d[a] ^= 1;
        else d[a]++, d[b]--;
    }
    for (int a = n - 1; a >= 0; --a) {
        if (abs(d[a]) > 1) return {};
        if (d[a] == 1) odd.push_back(a);
        if (g[a].size()) first = a;
    }
    if (odd.size() > (undirected ? 2 : 1)) return {};
    if (s == -1) {
        for (int a : odd) if (a != t) s = a;
        if (s == -1) s = t != -1 ? t : first;
    }
    if (odd.size() and d[s] != 1) return {};
    vector<int> path = hierholzer(g, s);
    if (t != -1 and path.size() and path.back() != t) return {};
    return path;
}

// Eulerian Circuit: an eulerian path that ends where it starts
// Time: O(V + E) | Space: O(V + E) | needs eulerian_path
vector<int> eulerian_circuit(vector<vector<pair<int, int>>> &g, int s = -1) {
    vector<int> p = eulerian_path(g, s, s);
    return p.size() and p[0] == p.back() ? p : vector<int>();
}
