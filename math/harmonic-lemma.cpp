// Harmonic Lemma: sum of floor(n / i) for l <= i <= r | O(sqrt(n))
// Note: n / i is the same q for every i in each block [i, j]
int harmonic_lemma(int n, int l, int r) {
    int s = 0;
    for (int i = l, j; i <= r; i = j + 1) {
        int q = n / i;
        j = (q == 0) ? r : min(r, n / q);
        s += q * (j - i + 1);
    }
    return s;
}
