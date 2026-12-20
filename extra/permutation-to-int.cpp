// Permutation To Int: distinct id in [0, n!) for each p | O(n)
// Note: not the lexicographic rank
// Warn: p is a permutation of 0..n-1, n <= 20
int permutation_to_int(const vector<int> &p) {
    int mask = 0, i = 0, r = 0;
    for (int x : p) {
        r = r * ++i + __builtin_popcountll(mask & -(1LL << x));
        mask |= 1LL << x;
    }
    return r;
}
