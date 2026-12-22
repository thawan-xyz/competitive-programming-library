// Count Mod: d >= 1 | number of x in [l, r] with x mod d = k O(1)
int count_mod(int l, int r, int d, int k) {
    return floor(r - k, d) - floor(l - 1 - k, d);
}
