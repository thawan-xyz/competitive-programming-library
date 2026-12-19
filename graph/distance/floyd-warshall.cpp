// Floyd-Warshall: d[i][j] = dist(i, j) | O(n^3)
// Warn: g[i][j] = 1e18 if no edge | d[i][i] < 0 on a negative cycle
vector<vector<int>> floyd_warshall(int n, vector<vector<int>> &g) {
    const int inf = 1e18;
    vector<vector<int>> d = g;
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) if (d[i][k] != inf) {
            for (int j = 0; j < n; ++j) if (d[k][j] != inf) {
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    return d;
}
