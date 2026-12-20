// Max Clique: vertices of a maximum clique | O(3^(n / 3)) | S(n)
// Note: max independent set = max clique of the complement
vector<int> max_clique(const vector<vector<int>> &g) {
    auto size = [](int x) -> int { return __builtin_popcountll(x); };
    auto first = [](int x) -> int { return __builtin_ctzll(x); };
    int n = g.size(), all = 0, best = 0;
    vector<int> adj(n);
    for (int a = 0; a < n; ++a) {
        all |= 1LL << a;
        for (int b : g[a]) if (b != a) adj[a] |= 1LL << b;
    }
    auto rec = [&](auto &self, int clique, int cand) -> void {
        if (size(clique) + size(cand) <= size(best)) return;
        if (cand == 0) return void(best = clique);
        int pivot = first(cand);
        for (int rest = cand; rest != 0; rest &= rest - 1) {
            int a = first(rest);
            if (size(cand & adj[a]) > size(cand & adj[pivot])) pivot = a;
        }
        for (int rest = cand & ~adj[pivot]; rest != 0; rest &= rest - 1) {
            int a = first(rest);
            self(self, clique | (1LL << a), cand & adj[a]);
            cand &= ~(1LL << a);
        }
    };
    rec(rec, 0, all);
    vector<int> res;
    for (int a = 0; a < n; ++a) if (best >> a & 1) res.push_back(a);
    return res;
}
