// Masks: submasks and sums over subsets and supersets

// submasks(mask): process(s) for every s subset of mask O(2^popcount(mask))
void submasks(int mask) {
    for (int s = mask; s > 0; s = mask & (s - 1)) process(s);
    process(0);
}

// sum_over_subsets(n, f): g[mask] = sum of f[s] for s subset of mask O(n 2^n)
vector<int> sum_over_subsets(int n, vector<int> f) {
    for (int i = 0; i < n; ++i) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (mask >> i & 1) f[mask] += f[mask ^ (1 << i)];
        }
    }
    return f;
}

// sum_over_supersets(n, f): g[mask] = sum of f[s] for mask subset of s O(n 2^n)
vector<int> sum_over_supersets(int n, vector<int> f) {
    for (int i = 0; i < n; ++i) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (not (mask >> i & 1)) f[mask] += f[mask | (1 << i)];
        }
    }
    return f;
}
