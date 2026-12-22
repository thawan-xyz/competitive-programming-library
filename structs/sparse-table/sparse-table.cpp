// Sparse Table: static range queries with an idempotent merge S(n log n)
// merge(x, y): merge(x, x) = x
// sparse_table(v): a[i] = v[i] O(n log n)
// query(l, r): merge(a[l], ..., a[r]) O(1)
struct sparse_table {
    vector<vector<int>> t;

    int merge(int x, int y) { return gcd(x, y); }

    sparse_table(const vector<int> &v): t(1, v) {
        for (int k = 1; (1 << k) <= v.size(); ++k) {
            t.emplace_back(v.size() - (1 << k) + 1);
            for (int i = 0; i < t[k].size(); ++i) {
                t[k][i] = merge(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    int query(int l, int r) {
        int k = __lg(r - l + 1);
        return merge(t[k][l], t[k][r - (1 << k) + 1]);
    }
};
