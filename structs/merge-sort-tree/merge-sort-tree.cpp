// Merge Sort Tree: count the values <= x in a range
// merge_sort_tree(v): a = v | O(n log n) | S(n log n)
// query(ql, qr, x): number of i in [ql, qr] with a[i] <= x | O(log^2 n)
struct merge_sort_tree {
    int n;
    vector<vector<int>> tree;

    merge_sort_tree(const vector<int> &v): n(v.size()), tree(4 * n) {
        auto build = [&](auto &self, int p, int l, int r) -> void {
            if (l == r) return void(tree[p] = {v[l]});
            int m = l + (r - l) / 2;
            self(self, 2 * p, l, m);
            self(self, 2 * p + 1, m + 1, r);
            ranges::merge(tree[2 * p], tree[2 * p + 1], back_inserter(tree[p]));
        };
        build(build, 1, 0, n - 1);
    }

    int query(int ql, int qr, int x) {
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            if (qr < l or r < ql) return 0;
            if (ql <= l and r <= qr) {
                return ranges::upper_bound(tree[p], x) - tree[p].begin();
            }
            int m = l + (r - l) / 2;
            return self(self, 2 * p, l, m) + self(self, 2 * p + 1, m + 1, r);
        };
        return rec(rec, 1, 0, n - 1);
    }
};
