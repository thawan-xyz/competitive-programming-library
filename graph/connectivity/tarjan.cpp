// Tarjan: comp[a] = strongly connected component of a O(n + m)
// Note: ids in topological order | undirected: 2-edge-connected
vector<int> tarjan(vector<vector<int>> &g, bool undirected = false) {
    int n = g.size(), timer = 0, m = 0;
    vector<int> in(n, -1), low(n), comp(n, -1), path;
    auto dfs = [&](auto &self, int a, int p) -> void {
        in[a] = low[a] = timer++;
        path.push_back(a);
        bool skip = undirected;
        for (int b : g[a]) {
            if (b == p and skip) skip = false;
            else if (in[b] == -1 or comp[b] == -1) {
                if (in[b] == -1) self(self, b, a);
                low[a] = min(low[a], low[b]);
            }
        }
        if (low[a] == in[a]) {
            while (comp[a] == -1) comp[path.back()] = m, path.pop_back();
            m++;
        }
    };
    for (int a = 0; a < n; ++a) if (in[a] == -1) dfs(dfs, a, -1);
    for (int &c : comp) c = m - 1 - c;
    return comp;
}

// condense(g, c): DAG of the components, no repeated edges O(n + m log m)
vector<vector<int>> condense(vector<vector<int>> &g, vector<int> &c) {
    vector<vector<int>> h(*max_element(c.begin(), c.end()) + 1);
    for (int a = 0; a < g.size(); ++a) {
        for (int b : g[a]) if (c[a] != c[b]) h[c[a]].push_back(c[b]);
    }
    for (auto &v : h) {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    }
    return h;
}
