// Iterative Segment Tree 2D: point set and rectangle query
// merge(l, r): l + r, with l on the left
// segment_tree_2d(r, c): a[0..r-1][0..c-1] = e | O(r c) | S(r c)
// segment_tree_2d(v): a = v | O(n m) | S(n m)
// update(i, j, x): a[i][j] = x | O(log n log m)
// query(r1, c1, r2, c2): merge of a[r1..r2][c1..c2] | O(log n log m)
// Warn: e is the identity of merge
struct segment_tree_2d {
    static constexpr int e = 0;
    int n, m;
    vector<vector<int>> t;

    int merge(int l, int r) { return l + r; }

    segment_tree_2d(int r, int c): n(__bit_ceil(r)), m(__bit_ceil(c)) {
        t.assign(2 * n, vector<int>(2 * m, e));
    }

    segment_tree_2d(const vector<vector<int>> &v): segment_tree_2d(v.size(), v[0].size()) {
        for (int i = 0; i < v.size(); ++i) {
            for (int j = 0; j < v[i].size(); ++j) t[n + i][m + j] = v[i][j];
        }
        for (int i = 2 * n - 1; i > 0; --i) {
            for (int j = m; j < 2 * m and i < n; ++j) {
                t[i][j] = merge(t[2 * i][j], t[2 * i + 1][j]);
            }
            for (int j = m - 1; j > 0; --j) {
                t[i][j] = merge(t[i][2 * j], t[i][2 * j + 1]);
            }
        }
    }

    void update(int i, int j, int x) {
        t[i += n][j += m] = x;
        for (int y = j / 2; y > 0; y /= 2) {
            t[i][y] = merge(t[i][2 * y], t[i][2 * y + 1]);
        }
        for (i /= 2; i > 0; i /= 2) {
            for (int y = j; y > 0; y /= 2) {
                t[i][y] = merge(t[2 * i][y], t[2 * i + 1][y]);
            }
        }
    }

    int query(int r1, int c1, int r2, int c2) {
        auto row = [&](int i) {
            int a = e, b = e;
            for (int l = c1 + m, r = c2 + m + 1; l < r; l /= 2, r /= 2) {
                if (l & 1) a = merge(a, t[i][l++]);
                if (r & 1) b = merge(t[i][--r], b);
            }
            return merge(a, b);
        };
        int a = e, b = e;
        for (int l = r1 + n, r = r2 + n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) a = merge(a, row(l++));
            if (r & 1) b = merge(row(--r), b);
        }
        return merge(a, b);
    }
};
