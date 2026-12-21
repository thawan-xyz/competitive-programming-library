// Parallel Binary Search: ans[i] = min t with check(i), or -1
// Note: check(i) runs after reset() and insert(0..t) | O((n + q) log n)
// Warn: needs reset, insert and check | check(i) stays true once true
vector<int> parallel_binary_search(int n, int q) {
    vector<int> low(q), high(q, n - 1), ans(q, -1);
    while (true) {
        vector<vector<int>> at(n);
        bool done = true;
        for (int i = 0; i < q; ++i) {
            if (low[i] > high[i]) continue;
            at[(low[i] + high[i]) / 2].push_back(i);
            done = false;
        }
        if (done) break;
        reset();
        for (int t = 0; t < n; ++t) {
            insert(t);
            for (int i : at[t]) {
                if (check(i)) ans[i] = t, high[i] = t - 1;
                else low[i] = t + 1;
            }
        }
    }
    return ans;
}
