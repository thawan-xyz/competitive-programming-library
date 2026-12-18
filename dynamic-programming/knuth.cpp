// Knuth Optimization: interval dp, best split of [l, r] in two parts
// Time: O(N^2) calls of cost | Space: O(N^2)
// Note: ans[l][r] = min of ans[l][k] + ans[k + 1][r] + cost(l, r)
// Note: needs cost(l, r) and opt[l][r - 1] <= opt[l][r] <= opt[l + 1][r]
int knuth(int n) {
    const int inf = 1e18;
    vector<vector<int>> ans(n + 2, vector<int>(n + 2));
    vector<vector<int>> opt(n + 2, vector<int>(n + 2));
    for (int l = n; l >= 1; --l) {
        ans[l][l] = cost(l, l);
        opt[l][l] = l;
        for (int r = l + 1; r <= n; ++r) {
            int c = cost(l, r);
            ans[l][r] = inf;
            int low = opt[l][r - 1], high = min(r - 1, opt[l + 1][r]);
            for (int k = low; k <= high; ++k) {
                int val = ans[l][k] + ans[k + 1][r] + c;
                if (val < ans[l][r]) ans[l][r] = val, opt[l][r] = k;
            }
        }
    }
    return ans[1][n];
}
