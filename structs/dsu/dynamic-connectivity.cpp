// Dynamic Connectivity: offline components while edges come and go
// dynamic_connectivity(n, q): n vertices, q times, no edges | O(q) | S(q)
// insert(a, b, ql, qr): edge a - b at times ql..qr | O(log q) | S(log q)
// compute(): ans[t] = components at time t | O(q + k log q log n)
// Note: k = number of calls to insert
// Warn: needs rollback_dsu
struct dynamic_connectivity {
    int n, q;
    vector<vector<pair<int, int>>> tree;

    dynamic_connectivity(int n, int q): n(n), q(q), tree(4 * q) {}

    void insert(int a, int b, int ql, int qr) {
        auto rec = [&](auto &self, int p, int l, int r) -> void {
            if (qr < l or r < ql) return;
            if (ql <= l and r <= qr) return tree[p].push_back({a, b});
            int m = l + (r - l) / 2;
            self(self, 2 * p, l, m);
            self(self, 2 * p + 1, m + 1, r);
        };
        rec(rec, 1, 0, q - 1);
    }

    vector<int> compute() {
        rollback_dsu dsu(n);
        vector<int> ans(q);
        auto rec = [&](auto &self, int p, int l, int r) -> void {
            int t = dsu.state();
            for (auto [a, b] : tree[p]) dsu.unite(a, b);
            if (l == r) {
                ans[l] = dsu.c;
            } else {
                int m = l + (r - l) / 2;
                self(self, 2 * p, l, m);
                self(self, 2 * p + 1, m + 1, r);
            }
            while (dsu.state() > t) dsu.rollback();
        };
        rec(rec, 1, 0, q - 1);
        return ans;
    }
};
