// Hierholzer: walks from s using every edge exactly once, the base of eulerian_path and eulerian_circuit
// Time: O(V + E) | Space: O(V + E)
// Note: g[a] has {b, id}, ids from 0, an undirected edge is in both lists with one id | returns the vertices or {}
vector<int> hierholzer(vector<vector<pair<int, int>>> &g, int s) {
    int m = 0;
    for (auto &edges : g) for (auto [b, id] : edges) m = max(m, id + 1);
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

// Eulerian Path: a path that uses every edge exactly once, from s to t, -1 for any, chosen by the degrees if needed
// Time: O(V + E) | Space: O(V + E)
// Note: needs hierholzer | undirected if every id is twice | at most 1 vertex with out - in = 1, or 2 of odd degree
vector<int> eulerian_path(vector<vector<pair<int, int>>> &g, int s = -1, int t = -1) {
    int n = g.size(), first = 0, m = 0, k = 0;
    vector<int> d(n), odd;
    for (auto &edges : g) for (auto [b, id] : edges) m = max(m, id + 1), k++;
    bool undirected = k == 2 * m;
    for (int a = 0; a < n; ++a) {
        for (auto [b, id] : g[a]) {
            if (undirected) d[a] ^= 1;
            else d[a]++, d[b]--;
        }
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

// Eulerian Circuit: a path that uses every edge exactly once and ends where it starts, at s or anywhere if s = -1
// Time: O(V + E) | Space: O(V + E)
// Note: needs hierholzer | undirected if every id is twice | in = out in every vertex, or every degree even
vector<int> eulerian_circuit(vector<vector<pair<int, int>>> &g, int s = -1) {
    int n = g.size(), m = 0, k = 0;
    vector<int> d(n);
    for (auto &edges : g) for (auto [b, id] : edges) m = max(m, id + 1), k++;
    bool undirected = k == 2 * m;
    for (int a = 0; a < n; ++a) {
        for (auto [b, id] : g[a]) {
            if (undirected) d[a] ^= 1;
            else d[a]++, d[b]--;
        }
    }
    for (int a = n - 1; a >= 0; --a) {
        if (d[a] != 0) return {};
        if (s == -1 and g[a].size()) s = a;
    }
    if (s == -1) s = 0;
    return hierholzer(g, s);
}
