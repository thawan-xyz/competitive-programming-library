// Hungarian Algorithm: minimum weight bipartite matching
// Time: O(N^2 * M) | Space: O(N + M)
// Note: min cost assignment, negate the matrix for max
// Note: answer[i] = column of row i, -1 if unmatched
pair<int, vector<int>> hungarian(const vector<vector<int>> &g) {
    const int inf = 1e18;
    int n = g.size(), m = g[0].size();
    if (n > m) {
        vector<vector<int>> t(m, vector<int>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) t[j][i] = g[i][j];
        }
        auto [cost, col] = hungarian(t);
        vector<int> row(n, -1);
        for (int j = 0; j < m; ++j) row[col[j]] = j;
        return {cost, row};
    }
    vector<int> pot_row(n + 1), pot_col(m + 1);
    vector<int> match(m + 1), prev_col(m + 1);
    for (int i = 1; i <= n; ++i) {
        match[0] = i;
        int col = 0;
        vector<int> min_cost(m + 1, inf);
        vector<bool> used(m + 1);
        do {
            used[col] = true;
            int row = match[col], delta = inf, next_col = 0;
            for (int j = 1; j <= m; ++j) if (not used[j]) {
                int cost = g[row - 1][j - 1] - pot_row[row] - pot_col[j];
                if (cost < min_cost[j]) min_cost[j] = cost, prev_col[j] = col;
                if (min_cost[j] < delta) delta = min_cost[j], next_col = j;
            }
            for (int j = 0; j <= m; ++j) {
                if (used[j]) pot_row[match[j]] += delta, pot_col[j] -= delta;
                else min_cost[j] -= delta;
            }
            col = next_col;
        } while (match[col] != 0);
        while (col != 0) {
            match[col] = match[prev_col[col]], col = prev_col[col];
        }
    }
    vector<int> answer(n, -1);
    for (int j = 1; j <= m; ++j) {
        if (match[j] != 0) answer[match[j] - 1] = j - 1;
    }
    return {-pot_col[0], answer};
}
