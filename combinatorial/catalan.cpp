// Catalan: paths from (0, 0) to (l, r) with x >= y always | O(1)
// Note: valid n brackets after o ( and c ) = catalan(n / 2 - c, n / 2 - o)
// Warn: needs mod and comb
int catalan(int l, int r) {
    if (l < 0 or r < 0 or l < r) return 0;
    return (comb(l + r, l) - comb(l + r, l + 1) + mod) % mod;
}
