// Bounded Subset Sum: max subset sum <= t | O(n max(w)) | S(max(w))
// Note: fast for a huge t with small weights
int bounded_subset_sum(const vector<int> &w, int t) {
    int n = w.size(), k = 0, s = 0;
    while (k < n and s + w[k] <= t) s += w[k++];
    if (k == n) return s;
    int m = *max_element(w.begin(), w.end());
    vector<int> cur(2 * m, -1), pre;
    cur[s - t + m] = k;
    for (int i = k; i < n; ++i) {
        pre = cur;
        for (int x = 0; x < m; ++x) {
            cur[x + w[i]] = max(cur[x + w[i]], pre[x]);
        }
        for (int x = 2 * m - 1; x > m; --x) {
            for (int j = max<int>(0, pre[x]); j < cur[x]; ++j) {
                cur[x - w[j]] = max(cur[x - w[j]], j);
            }
        }
    }
    int x = m;
    while (cur[x] == -1) x--;
    return x + t - m;
}
