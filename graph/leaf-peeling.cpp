// Leaf Peeling: {diameter in edges, centers} of the tree g | O(n) | S(n)
// Warn: vertices are first..size(g)-1, first = 0 or 1
pair<int, vector<int>> leaf_peeling(int first, const vector<vector<int>> &g) {
    int n = g.size() - first, layers = 0;
    if (n == 1) return {0, {first}};
    vector<int> d(g.size()), leaves, next;
    for (int a = first; a < g.size(); ++a) {
        d[a] = g[a].size();
        if (d[a] == 1) leaves.push_back(a);
    }
    while (n > 2) {
        n -= leaves.size(), layers++;
        next.clear();
        for (int a : leaves) {
            for (int b : g[a]) if (--d[b] == 1) next.push_back(b);
        }
        swap(leaves, next);
    }
    return {2 * layers + (leaves.size() == 2), leaves};
}
