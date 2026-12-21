// Binomial Inversion: f from g | O(n^2) | S(n)
// Note: g[i] = sum of C(j, i) * f[j] for j >= i
// Note: f[i] = sum of (-1)^(j - i) * C(j, i) * g[j] for j >= i
// Warn: needs mod and comb
vector<int> binomial_inversion(const vector<int> &g) {
    int n = g.size();
    vector<int> f(n);
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            int x = comb(j, i) * g[j] % mod;
            f[i] = ((j - i) % 2 == 0 ? f[i] + x : f[i] - x + mod) % mod;
        }
    }
    return f;
}
