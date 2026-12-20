// Mo Tree: ans[i] = answer on a - b of query {a, b, c, i} | O(n sqrt(q))
// Note: fill cur, insert and remove | v[a] = value of a
// Warn: c = lca(a, b) with the tree rooted at 0
vector<int> mo_tree(vector<vector<int>> &g, vector<int> &v, vector<array<int, 4>> &q) {
    int n = g.size();
    vector<int> tin(n), tout(n), order;
    auto dfs = [&](auto &self, int a, int p) -> void {
        tin[a] = order.size();
        order.push_back(a);
        for (int b : g[a]) if (b != p) self(self, b, a);
        tout[a] = order.size();
        order.push_back(a);
    };
    dfs(dfs, 0, -1);
    auto hilbert = [&](int x, int y) {
        int h = 0;
        for (int s = 25; s >= 0; --s) {
            int rx = (x >> s) & 1, ry = (y >> s) & 1;
            h = (h << 2) | ((3 * rx) ^ ry);
            if (ry == 0) {
                x ^= -rx, y ^= -rx;
                swap(x, y);
            }
        }
        return h;
    };
    vector<array<int, 5>> s;
    for (auto [a, b, c, i] : q) {
        if (tin[a] > tin[b]) swap(a, b);
        int ql = c == a ? tin[a] : tout[a], qr = tin[b];
        s.push_back({hilbert(ql, qr), ql, qr, c == a ? -1 : c, i});
    }
    sort(s.begin(), s.end());
    int cur = 0;
    auto insert = [&](int x) {};
    auto remove = [&](int x) {};
    vector<bool> on(n);
    auto toggle = [&](int a) {
        if (on[a]) remove(v[a]);
        else insert(v[a]);
        on[a] = not on[a];
    };
    vector<int> ans(q.size());
    int l = 0, r = -1;
    for (auto [h, ql, qr, c, i] : s) {
        while (l > ql) toggle(order[--l]);
        while (r < qr) toggle(order[++r]);
        while (l < ql) toggle(order[l++]);
        while (r > qr) toggle(order[r--]);
        if (c != -1) insert(v[c]);
        ans[i] = cur;
        if (c != -1) remove(v[c]);
    }
    return ans;
}
