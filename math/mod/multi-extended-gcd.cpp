// Multi Extended GCD: c with sum of a[i] * c[i] = gcd(a) | O(n log m)
// Warn: needs extended_gcd | c[i] can grow fast with n
vector<int> multi_extended_gcd(const vector<int> &a) {
    int n = a.size(), g = a[0];
    vector<int> c(n, 1), h(n);
    for (int i = 1; i < n; ++i) {
        auto [x, y] = extended_gcd(g, a[i]);
        g = gcd(g, a[i]), h[i] = x, c[i] = y;
    }
    for (int i = n - 1, p = 1; i >= 0; --i) c[i] *= p, p *= h[i];
    return c;
}
