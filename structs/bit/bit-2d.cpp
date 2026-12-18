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
