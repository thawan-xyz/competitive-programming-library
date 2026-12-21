/*
Stirling Numbers: c(n, k) of the first kind, s(n, k) of the second
Note: c(n, k) = permutations of n elements with k cycles
Note: s(n, k) = ways to split n elements into k nonempty groups
Warn: needs mod | rows need ntt | s row and s(n, k) need mod_pow, invf
*/

/*
t[i][k] = c(i, k) for i, k <= n | O(n^2) | S(n^2)
*/
vector<vector<int>> stirling1_table(int n) {
    vector<vector<int>> t(n + 1, vector<int>(n + 1));
    t[0][0] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int k = 1; k <= i; ++k) {
            t[i][k] = (t[i - 1][k - 1] + (i - 1) * t[i - 1][k]) % mod;
        }
    }
    return t;
}

/*
t[i][k] = s(i, k) for i, k <= n | O(n^2) | S(n^2)
*/
vector<vector<int>> stirling2_table(int n) {
    vector<vector<int>> t(n + 1, vector<int>(n + 1));
    t[0][0] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int k = 1; k <= i; ++k) {
            t[i][k] = (t[i - 1][k - 1] + k * t[i - 1][k]) % mod;
        }
    }
    return t;
}

/*
row[k] = c(n, k) for k <= n | O(n log^2 n) | S(n)
*/
vector<int> stirling1_row(int n) {
    auto rec = [&](auto &self, int l, int r) -> vector<int> {
        if (r - l == 1) return {l, 1};
        int m = (l + r) / 2;
        return convolution<mod>(self(self, l, m), self(self, m, r));
    };
    return n == 0 ? vector<int>{1} : rec(rec, 0, n);
}

/*
row[k] = s(n, k) for k <= n | O(n log n) | S(n)
*/
vector<int> stirling2_row(int n) {
    vector<int> a(n + 1), b(n + 1);
    for (int i = 0; i <= n; ++i) {
        a[i] = i % 2 == 0 ? invf[i] : mod - invf[i];
        b[i] = mod_pow(i, n, mod) * invf[i] % mod;
    }
    vector<int> row = convolution<mod>(a, b);
    row.resize(n + 1);
    return row;
}

/*
s(n, k) | O(k log n)
*/
int stirling2(int n, int k) {
    int s = 0;
    for (int j = 0; j <= k; ++j) {
        int x = mod_pow(j, n, mod) * invf[j] % mod * invf[k - j] % mod;
        s = (k - j) % 2 == 0 ? (s + x) % mod : (s - x + mod) % mod;
    }
    return s;
}
