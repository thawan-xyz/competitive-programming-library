// Block-Cut Tree: one node for each vertex and for each block | O(n + m)
// Note: nodes 0..n-1 are vertices and nodes >= n are biconnected blocks
vector<vector<int>> block_cut_tree(const vector<vector<int>> &g) {
    int n = g.size(), t = 0;
    vector<int> tin(n, -1), low(n), st;
    vector<vector<int>> bct(n);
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
            if (low[b] < tin[a]) continue;
            int i = bct.size();
            bct.push_back({a});
            bct[a].push_back(i);
            int c = -1;
            while (c != b) {
                c = st.back();
                st.pop_back();
                bct[i].push_back(c);
                bct[c].push_back(i);
            }
        }
    };
    for (int a = 0; a < n; ++a) if (tin[a] == -1) dfs(dfs, a, -1);
    return bct;
}
