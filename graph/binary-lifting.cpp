// Binary Lifting: k-th ancestor, lca and paths in a forest
// binary_lifting(g): d[a] = depth of a | O(n log n) | S(n log n)
// kth(a, k): k-th ancestor of a, the root if k > d[a] | O(log n)
// lca(a, b): lowest common ancestor of a and b | O(log n)
// dist(a, b): d[a] + d[b] - 2 d[lca(a, b)] | O(log n)
// path(a, b, k): k-th vertex of a -> b, 0 = a, b if k > dist | O(log n)
// Warn: each tree is rooted at its smallest vertex
// Warn: lca, dist and path need a and b in the same tree
struct binary_lifting {
    int log;
    vector<int> d;
    vector<vector<int>> up;

    binary_lifting(vector<vector<int>> &g) {
        int n = g.size();
        log = __bit_width(n);
        d.assign(n, -1), up.assign(log, vector<int>(n));
        for (int s = 0; s < n; ++s) if (d[s] == -1) {
            vector<int> q = {s};
            d[s] = 0, up[0][s] = s;
            for (int i = 0; i < q.size(); ++i) {
                for (int b : g[q[i]]) if (d[b] == -1) {
                    d[b] = d[q[i]] + 1, up[0][b] = q[i];
                    q.push_back(b);
                }
            }
        }
        for (int k = 1; k < log; ++k) {
            for (int a = 0; a < n; ++a) up[k][a] = up[k - 1][up[k - 1][a]];
        }
    }

    int kth(int a, int k) {
        k = min(k, d[a]);
        for (int i = 0; i < log; ++i) if (k >> i & 1) a = up[i][a];
        return a;
    }

    int lca(int a, int b) {
        if (d[a] < d[b]) swap(a, b);
        a = kth(a, d[a] - d[b]);
        if (a == b) return a;
        for (int i = log - 1; i >= 0; --i) {
            if (up[i][a] != up[i][b]) a = up[i][a], b = up[i][b];
        }
        return up[0][a];
    }

    int dist(int a, int b) { return d[a] + d[b] - 2 * d[lca(a, b)]; }

    int path(int a, int b, int k) {
        int p = lca(a, b), l = d[a] - d[p], r = d[b] - d[p];
        k = min(k, l + r);
        return k <= l ? kth(a, k) : kth(b, l + r - k);
    }
};
