// Degree Orientation: a - b becomes a -> b if deg(a) < deg(b) | O(n + m)
// Note: ties by index | acyclic, size(out[a]) <= sqrt(2 * m) | S(n + m)
vector<vector<int>> degree_orientation(const vector<vector<int>> &g) {
    int n = g.size();
    vector<vector<int>> out(n);
    for (int a = 0; a < n; ++a) {
        for (int b : g[a]) {
            if (pair(g[a].size(), a) > pair(g[b].size(), b)) continue;
            out[a].push_back(b);
        }
    }
    return out;
}
