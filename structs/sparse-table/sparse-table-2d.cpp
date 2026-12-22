// Sparse Table 2D: static rectangle query S(n m log n log m)
// merge(x, y): merge(x, x) = x
// sparse_table_2d(v): a[i][j] = v[i][j] O(n m log n log m)
// query(r1, c1, r2, c2): merge of a[r1..r2][c1..c2] O(1)
struct sparse_table_2d {
    vector<vector<vector<vector<int>>>> t;

    int merge(int x, int y) { return gcd(x, y); }

    sparse_table_2d(const vector<vector<int>> &v) {
        int n = v.size(), m = v[0].size();
        int ln = __lg(n) + 1, lm = __lg(m) + 1;
        t.assign(ln, vector(lm, v));
        for (int x = 0; x < ln; ++x) {
            for (int y = 0; y < lm; ++y) {
                if (x == 0 and y == 0) continue;
                auto &s = t[x][y], &p = x ? t[x - 1][y] : t[x][y - 1];
                int dx = x ? 1 << (x - 1) : 0, dy = x ? 0 : 1 << (y - 1);
                for (int i = 0; i + (1 << x) <= n; ++i) {
                    for (int j = 0; j + (1 << y) <= m; ++j) {
                        s[i][j] = merge(p[i][j], p[i + dx][j + dy]);
                    }
                }
            }
        }
    }

    int query(int r1, int c1, int r2, int c2) {
        int x = __lg(r2 - r1 + 1), y = __lg(c2 - c1 + 1);
        r2 -= (1 << x) - 1, c2 -= (1 << y) - 1;
        auto &s = t[x][y];
        int top = merge(s[r1][c1], s[r1][c2]);
        return merge(top, merge(s[r2][c1], s[r2][c2]));
    }
};
