// Heavy-Light Decomposition: a path becomes O(log n) ranges of ids
// hld(g, e): values on vertices, or on edges if e | O(n) | S(n)
// edge(u, v): id of the edge u - v | O(1)
// subtree(v): {l, r} = ids of the subtree of v | O(1)
// path(a, b): {l, r, up} from a to b, up = true walks r -> l | O(log n)
// Warn: v is at id[v] | if e, u - v is at edge(u, v)
struct hld {
    bool e;
    vector<int> p, h, s, id;

    hld(vector<vector<int>> &g, bool e): e(e) {
        int n = g.size(), t = 0;
        p = h = s = id = vector<int>(n);
        auto dfs = [&](auto &self, int a) -> void {
            s[a] = 1;
            for (int &b : g[a]) if (b != p[a]) {
                p[b] = a, self(self, b), s[a] += s[b];
                if (g[a][0] == p[a] or s[b] > s[g[a][0]]) swap(b, g[a][0]);
            }
        };
        auto decompose = [&](auto &self, int a) -> void {
            id[a] = t++;
            for (int b : g[a]) if (b != p[a]) {
                h[b] = (b == g[a][0] ? h[a] : b), self(self, b);
            }
        };
        for (int i = 0; i < n; ++i) if (s[i] == 0) {
            p[i] = h[i] = i, dfs(dfs, i), decompose(decompose, i);
        }
    }

    int edge(int u, int v) { return max(id[u], id[v]); }

    tuple<int, int> subtree(int v) {
        return {id[v] + e, id[v] + s[v] - 1};
    }

    vector<tuple<int, int, bool>> path(int a, int b) {
        vector<tuple<int, int, bool>> up, down;
        while (h[a] != h[b]) {
            if (id[h[a]] > id[h[b]]) {
                up.push_back({id[h[a]], id[a], true});
                a = p[h[a]];
            } else {
                down.push_back({id[h[b]], id[b], false});
                b = p[h[b]];
            }
        }
        if (id[a] > id[b]) {
            up.push_back({id[b] + e, id[a], true});
        } else if (id[a] + e <= id[b]) {
            down.push_back({id[a] + e, id[b], false});
        }
        up.insert(up.end(), down.rbegin(), down.rend());
        return up;
    }
};
