// Kuhn: max matching of a bipartite graph | O(n m), usually much faster | S(n)
// Note: match[a] = vertex matched with a, or -1
vector<int> kuhn(const vector<vector<int>> &g) {
    int n = g.size(), itr = 0;
    vector<int> match(n, -1), vis(n, -1), side(n, -1);
    for (int s = 0; s < n; ++s) {
        if (side[s] != -1) continue;
        vector<int> q = {s};
        side[s] = 0;
        for (int i = 0; i < q.size(); ++i) {
            for (int b : g[q[i]]) {
                if (side[b] != -1) continue;
                side[b] = side[q[i]] ^ 1;
                q.push_back(b);
            }
        }
    }
    auto dfs = [&](auto &self, int a) -> bool {
        if (vis[a] == itr) return false;
        vis[a] = itr;
        for (int b : g[a]) {
            if (match[b] != -1) continue;
            match[a] = b, match[b] = a;
            return true;
        }
        for (int b : g[a]) {
            if (not self(self, match[b])) continue;
            match[a] = b, match[b] = a;
            return true;
        }
        return false;
    };
    for (bool found = true; found; ++itr) {
        found = false;
        for (int a = 0; a < n; ++a) {
            if (side[a] == 0 and match[a] == -1) found |= dfs(dfs, a);
        }
    }
    return match;
}
