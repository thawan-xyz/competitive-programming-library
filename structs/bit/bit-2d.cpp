// 2D Binary Indexed Tree: point update and prefix sum on a matrix
// bit_2d(n, m): a[0..n-1][0..m-1] = 0 | O(n m) | S(n m)
// update(r, c, x): a[r][c] += x | O(log n log m)
// prefix(r, c): sum of a[i][j] with i <= r and j <= c | O(log n log m)
struct bit_2d {
    int n, m;
    vector<vector<int>> t;

    bit_2d(int n, int m): n(n), m(m), t(n + 1, vector<int>(m + 1)) {}

    void update(int r, int c, int x) {
        for (int i = r + 1; i <= n; i += i & -i) {
            for (int j = c + 1; j <= m; j += j & -j) t[i][j] += x;
        }
    }

    int prefix(int r, int c) {
        int s = 0;
        for (int i = r + 1; i > 0; i -= i & -i) {
            for (int j = c + 1; j > 0; j -= j & -j) s += t[i][j];
        }
        return s;
    }
};
