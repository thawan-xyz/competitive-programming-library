// Count Mod: d >= 1 | number of x in [l, r] with x mod d = k O(1)
int count_mod(int l, int r, int d, int k) {
    l += ((k - l) % d + d) % d;
    return l > r ? 0 : (r - l) / d + 1;
}
