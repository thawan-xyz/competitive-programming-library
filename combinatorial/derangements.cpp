// Derangements: d[i] = permutations p of i with p[j] != j | O(n) | S(n)
// Warn: needs mod
vector<int> derangements(int n) {
    vector<int> d(n + 1);
    d[0] = 1;
    for (int i = 2; i <= n; ++i) {
        d[i] = (i - 1) * (d[i - 1] + d[i - 2]) % mod;
    }
    return d;
}
