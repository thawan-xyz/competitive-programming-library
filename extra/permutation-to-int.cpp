// Permutation to Int: n <= 20 | distinct id in [0, n!) for each p O(n)
// Note: p is a permutation of 0..n-1, not the lexicographic rank
int permutation_to_int(const vector<int> &p) {
    int mask = 0, i = 0, r = 0;
    for (int x : p) {
        r = r * ++i + __builtin_popcountll(mask & -(1LL << x));
        mask |= 1LL << x;
    }
    return r;
}
