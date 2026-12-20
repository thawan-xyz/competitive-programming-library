// Matrix: product and power modulo mod
// Note: min-plus (min walk): 1e18, r[i][i] = 0, min of a[i][k] + b[k][j]
// Note: max-plus (max walk): -1e18, r[i][i] = 0, max of a[i][k] + b[k][j]
// Warn: needs mod
using matrix = vector<vector<int>>;

// c[i][j] = sum of a[i][k] * b[k][j], % mod | O(n m h) | S(n m)
matrix operator*(const matrix &a, const matrix &b) {
    int n = a.size(), m = b[0].size(), h = b.size();
    matrix c(n, vector<int>(m));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < h; ++k) {
            for (int j = 0; j < m; ++j) {
                c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % mod;
            }
        }
    }
    return c;
}

// a^e, % mod | O(n^3 log e) | S(n^2)
matrix mod_pow(matrix a, int e) {
    int n = a.size();
    matrix r(n, vector<int>(n));
    for (int i = 0; i < n; ++i) r[i][i] = 1;
    while (e > 0) {
        if (e & 1) r = r * a;
        a = a * a, e >>= 1;
    }
    return r;
}
