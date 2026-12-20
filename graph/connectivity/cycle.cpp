// Cycle: vertices of a cycle in order, or {} if none | O(n + m) | S(n)
// Note: undirected skips the edge back to the parent only once
vector<int> find_cycle(const vector<vector<int>> &g, bool undirected) {
    int n = g.size();
    vector<int> state(n), parent(n), cycle;
    auto dfs = [&](auto &self, int a, int p) -> bool {
        state[a] = 1;
        bool skip = undirected;
        for (int b : g[a]) {
            if (b == p and skip) {
                skip = false;
                continue;
            }
            if (state[b] == 1) {
                for (int c = a; c != b; c = parent[c]) cycle.push_back(c);
                cycle.push_back(b);
                reverse(cycle.begin(), cycle.end());
                return true;
            }
            if (state[b] == 0) {
                parent[b] = a;
                if (self(self, b, a)) return true;
            }
        }
        state[a] = 2;
        return false;
    };
    for (int a = 0; a < n; ++a) {
        if (state[a] == 0 and dfs(dfs, a, -1)) return cycle;
    }
    return {};
}
