// Dinic: max flow from s to t, with a min cut and the saturated edges S(n + m)
// dinic(n): n vertices, no edges O(n)
// insert(a, b, c, undirected): edge a -> b with capacity c O(1)
// flow(s, t): max flow s -> t O(n^2 m)
// source_side(a): after flow | a is on the s side of a min cut O(1)
// saturated_edges(): after flow | edges a -> b with flow = c O(m)
// Note: flow is O(m sqrt(n)) if every c = 1
struct dinic {
    static constexpr int inf = 1e18;
    struct edge { int b, c, i; bool o; };

    vector<vector<edge>> g;
    vector<int> lvl, ptr;

    dinic(int n): g(n), lvl(n), ptr(n) {}

    void insert(int a, int b, int c, bool undirected = false) {
        int i = g[b].size(), j = g[a].size();
        g[a].push_back({b, c, i, true});
        g[b].push_back({a, undirected ? c : 0, j, undirected});
    }

    int dfs(int a, int t, int f) {
        if (a == t or f == 0) return f;
        for (int &i = ptr[a]; i < g[a].size(); ++i) {
            edge &e = g[a][i];
            if (lvl[e.b] != lvl[a] + 1) continue;
            int d = dfs(e.b, t, min(f, e.c));
            if (d > 0) return e.c -= d, g[e.b][e.i].c += d, d;
        }
        return 0;
    }

    int flow(int s, int t) {
        int f = 0;
        while (true) {
            fill(lvl.begin(), lvl.end(), -1), lvl[s] = 0;
            vector<int> q = {s};
            for (int i = 0; i < q.size(); ++i) {
                for (auto &e : g[q[i]]) if (e.c > 0 and lvl[e.b] == -1) {
                    lvl[e.b] = lvl[q[i]] + 1, q.push_back(e.b);
                }
            }
            if (lvl[t] == -1) return f;
            fill(ptr.begin(), ptr.end(), 0);
            while (int d = dfs(s, t, inf)) f += d;
        }
    }

    bool source_side(int a) { return lvl[a] != -1; }

    vector<pair<int, int>> saturated_edges() {
        vector<pair<int, int>> r;
        for (int a = 0; a < g.size(); ++a) {
            for (auto &e : g[a]) {
                if (e.o and e.c == 0) r.push_back({a, e.b});
            }
        }
        return r;
    }
};
