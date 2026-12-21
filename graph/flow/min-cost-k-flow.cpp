// Min Cost K-Flow: up to k units from s to t with min total cost
// min_cost_k_flow(n): n vertices, no edges | O(n) | S(n)
// insert(a, b, w, c): edge a -> b with capacity w and cost c | O(1)
// cost_flow(s, t, k): {cost, flow} with flow <= k | O(f m log n)
// saturated_edges(): after cost_flow | edges a -> b with flow = w | O(m)
// Note: cost_flow gives {-1, -1} on a negative cycle
// Note: without negative costs, h can start as zeros instead of spfa
// Warn: needs spfa
struct min_cost_k_flow {
    static constexpr int inf = 1e18;
    struct edge { int b, i, w, c; bool o; };

    int n;
    vector<vector<edge>> g;
    vector<int> d, h, p, e;

    min_cost_k_flow(int n): n(n), g(n), d(n), h(n), p(n), e(n) {}

    void insert(int a, int b, int w, int c) {
        int i = g[b].size(), j = g[a].size();
        g[a].push_back({b, i, w, c, true});
        g[b].push_back({a, j, 0, -c, false});
    }

    bool dijkstra(int s, int t) {
        fill(d.begin(), d.end(), inf), d[s] = 0;
        priority_queue<pair<int, int>> pq;
        pq.push({0, s});
        while (pq.size()) {
            auto [x, a] = pq.top();
            pq.pop();
            if (d[a] < -x) continue;
            for (int i = 0; i < g[a].size(); ++i) {
                auto [b, j, w, c, o] = g[a][i];
                int v = d[a] + c + h[a] - h[b];
                if (w == 0 or v >= d[b]) continue;
                d[b] = v, p[b] = a, e[b] = i, pq.push({-v, b});
            }
        }
        return d[t] != inf;
    }

    pair<int, int> cost_flow(int s, int t, int k = inf) {
        vector<vector<pair<int, int>>> adj(n);
        for (int a = 0; a < n; ++a) {
            for (auto &x : g[a]) {
                if (x.w > 0) adj[a].push_back({x.b, x.c});
            }
        }
        h = spfa(s, adj);
        if (h.empty()) return {-1, -1};
        int f = 0, cost = 0;
        while (f < k and dijkstra(s, t)) {
            for (int a = 0; a < n; ++a) if (d[a] != inf) h[a] += d[a];
            int x = k - f;
            for (int a = t; a != s; a = p[a]) x = min(x, g[p[a]][e[a]].w);
            for (int a = t; a != s; a = p[a]) {
                edge &y = g[p[a]][e[a]];
                y.w -= x, g[a][y.i].w += x, cost += x * y.c;
            }
            f += x;
        }
        return {cost, f};
    }

    vector<pair<int, int>> saturated_edges() {
        vector<pair<int, int>> r;
        for (int a = 0; a < n; ++a) {
            for (auto &x : g[a]) {
                if (x.o and x.w == 0) r.push_back({a, x.b});
            }
        }
        return r;
    }
};
