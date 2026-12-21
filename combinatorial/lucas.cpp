/*
Lucas: C(n, k) % mod for huge n and k | O(log n / log mod)
Warn: mod prime | needs comb for values < mod
*/
int lucas(int n, int k) {
    if (k > n) return 0;
    if (k == 0) return 1;
    return lucas(n / mod, k / mod) * comb(n % mod, k % mod) % mod;
}
