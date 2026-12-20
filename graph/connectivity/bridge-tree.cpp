// Bridge Tree: one node for each 2-edge-connected component | O(n + m)
// Note: returns {tree, id}, id[a] = node of a | tree edges = bridges
pair<vector<vector<int>>, vector<int>> bridge_tree(const vector<vector<int>> &g) {
    int n = g.size(), t = 0;
    vector<int> tin(n, -1), low(n), id(n), st;
    vector<vector<int>> bt;
    auto dfs = [&](auto &self, int a, int p) -> void {
        tin[a] = low[a] = t++;
        st.push_back(a);
        bool parent = true;
        for (int b : g[a]) {
            if (b == p and parent) {
                parent = false;
                continue;
            }
            if (tin[b] != -1) {
                low[a] = min(low[a], tin[b]);
                continue;
            }
            self(self, b, a);
            low[a] = min(low[a], low[b]);
        }
        if (low[a] != tin[a]) return;
        int c = -1;
        while (c != a) {
            c = st.back();
            st.pop_back();
            id[c] = bt.size();
        }
        bt.emplace_back();
    };
    for (int a = 0; a < n; ++a) if (tin[a] == -1) dfs(dfs, a, -1);
    for (int a = 0; a < n; ++a) {
        for (int b : g[a]) if (id[a] != id[b]) bt[id[a]].push_back(id[b]);
    }
    return {bt, id};
}
