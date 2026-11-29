// Degree Orientation: directs each edge of an undirected graph from the lower degree to the higher, ties by index
// Time: O(V + E) | Space: O(V + E)
// Note: the result is acyclic and every vertex has at most sqrt(2E) outgoing edges, for O(E sqrt E) like triangles
vector<vector<int>> degree_orientation(const vector<vector<int>> &g) {
    int n = g.size();
    vector<vector<int>> out(n);
    for (int a = 0; a < n; ++a) {
        for (int b : g[a]) if (pair(g[a].size(), a) < pair(g[b].size(), b)) {
            out[a].push_back(b);
        }
    }
    return out;
}
