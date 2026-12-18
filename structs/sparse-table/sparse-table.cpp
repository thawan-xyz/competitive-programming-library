// Sparse Table: static range queries, idempotent merge (min, max, gcd)
// Time: O(N log N) build, O(1) query | Space: O(N log N)
// Note: query(l, r) is [l, r] | merge(x, x) = x, the halves overlap
struct sparse_table {
    vector<vector<int>> t;

    static int merge(int x, int y) { return gcd(x, y); }

    sparse_table(const vector<int> &a): t(1, a) {
        for (int k = 1; (1 << k) <= a.size(); ++k) {
            t.emplace_back(a.size() - (1 << k) + 1);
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
