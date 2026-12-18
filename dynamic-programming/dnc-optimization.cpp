// Divide and Conquer Optimization: 1..n in k contiguous groups, min cost
// Time: O(K N log N) calls of cost | Space: O(N)
// Note: needs cost(l, r), the cost of the group [l, r]
// Note: the best end of a group never moves left as its start grows
int dnc_optimization(int n, int k) {
    const int inf = 1e18;
    vector<int> prev(n + 2, inf), cur(n + 2, inf);
    prev[n + 1] = 0;
    auto rec = [&](auto &self, int l, int r, int low, int high) -> void {
        if (l > r) return;
        int m = (l + r) / 2, opt = high;
        cur[m] = inf;
        for (int i = max(m, low); i <= high; ++i) {
            if (prev[i + 1] == inf) continue;
            int val = cost(m, i) + prev[i + 1];
            if (val < cur[m]) cur[m] = val, opt = i;
        }
        self(self, l, m - 1, low, opt);
        self(self, m + 1, r, opt, high);
    };
    for (int i = 0; i < k; ++i) {
        rec(rec, 1, n, 1, n);
        cur[n + 1] = inf;
        swap(prev, cur);
    }
    return prev[1];
}
