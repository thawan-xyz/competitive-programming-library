struct segment_tree {
    static constexpr int e = 0;
    int n;
    vector<int> t;

    static int merge(int l, int r) { return l + r; }

    segment_tree(int s): n(__bit_ceil(s)), t(2 * n, e) {}

    segment_tree(const vector<int> &a): segment_tree(a.size()) {
        for (int i = 0; i < a.size(); ++i) t[n + i] = a[i];
        for (int i = n - 1; i > 0; --i) {
            t[i] = merge(t[2 * i], t[2 * i + 1]);
        }
    }

    void update(int i, int x) {
        for (t[i += n] = x, i /= 2; i > 0; i /= 2) {
            t[i] = merge(t[2 * i], t[2 * i + 1]);
        }
    }

    int query(int l, int r) {
        int a = e, b = e;
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) a = merge(a, t[l++]);
            if (r & 1) b = merge(t[--r], b);
        }
        return merge(a, b);
    }
};
