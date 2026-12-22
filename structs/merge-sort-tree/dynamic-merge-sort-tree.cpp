// Dynamic Merge Sort Tree: count values <= x in a range, with point set
// dynamic_merge_sort_tree(v): a = v | O(n log^2 n) | S(n log n)
// update(i, x): a[i] = x | O(log^2 n)
// query(l, r, x): number of i in [l, r] with a[i] <= x | O(log^2 n)
// Warn: needs ordered_set
struct dynamic_merge_sort_tree {
    int n;
    vector<int> a;
    vector<ordered_set<pair<int, int>>> tree;

    dynamic_merge_sort_tree(const vector<int> &v): n(v.size()), a(v), tree(2 * n) {
        for (int i = 0; i < n; ++i) {
            for (int j = i + n; j > 0; j >>= 1) tree[j].insert({a[i], i});
        }
    }

    void update(int i, int x) {
        for (int j = i + n; j > 0; j >>= 1) {
            tree[j].erase({a[i], i});
            tree[j].insert({x, i});
        }
        a[i] = x;
    }

    int query(int l, int r, int x) {
        int c = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) c += tree[l++].order_of_key({x, n});
            if (r & 1) c += tree[--r].order_of_key({x, n});
        }
        return c;
    }
};
