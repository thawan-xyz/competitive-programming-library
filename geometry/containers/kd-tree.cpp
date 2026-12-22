// KD-Tree: static 2D points, nearest point and rectangle count S(n)
// kd_tree(v): points v O(n log n)
// nearest(x, y): min dist2 to (x, y), or inf O(log n)
// count(qx1, qy1, qx2, qy2): in [qx1, qx2] x [qy1, qy2] O(sqrt(n))
// Note: nearest is O(log n) on average
struct kd_tree {
    static constexpr int inf = 9e18;
    vector<pair<int, int>> p;
    vector<array<int, 4>> box;

    kd_tree(const vector<pair<int, int>> &v): p(v), box(v.size()) {
        auto build = [&](auto &self, int l, int r, int k) -> void {
            if (l >= r) return;
            int m = (l + r) / 2;
            auto cmp = [&](auto &a, auto &b) {
                return k ? a.second < b.second : a < b;
            };
            nth_element(p.begin() + l, p.begin() + m, p.begin() + r, cmp);
            auto [lx, ly] = p[l];
            box[m] = {lx, lx, ly, ly};
            for (int i = l; i < r; ++i) {
                auto &[x1, x2, y1, y2] = box[m];
                auto [x, y] = p[i];
                x1 = min(x1, x), x2 = max(x2, x);
                y1 = min(y1, y), y2 = max(y2, y);
            }
            self(self, l, m, k ^ 1), self(self, m + 1, r, k ^ 1);
        };
        build(build, 0, p.size(), 0);
    }

    int nearest(int x, int y) {
        int best = inf;
        auto rec = [&](auto &self, int l, int r, int k) -> void {
            if (l >= r) return;
            int m = (l + r) / 2;
            auto [x1, x2, y1, y2] = box[m];
            int dx = max<int>({0, x1 - x, x - x2});
            int dy = max<int>({0, y1 - y, y - y2});
            // manhattan: dx + dy | chebyshev: max(dx, dy)
            if (dx * dx + dy * dy >= best) return;
            auto [px, py] = p[m];
            int ex = px - x, ey = py - y;
            // manhattan: abs(ex) + abs(ey) | chebyshev: max(abs(ex), abs(ey))
            best = min(best, ex * ex + ey * ey);
            if (k ? y < py : x < px) {
                self(self, l, m, k ^ 1), self(self, m + 1, r, k ^ 1);
            } else {
                self(self, m + 1, r, k ^ 1), self(self, l, m, k ^ 1);
            }
        };
        rec(rec, 0, p.size(), 0);
        return best;
    }

    int count(int qx1, int qy1, int qx2, int qy2) {
        auto rec = [&](auto &self, int l, int r) -> int {
            if (l >= r) return 0;
            int m = (l + r) / 2;
            auto [x1, x2, y1, y2] = box[m];
            if (x2 < qx1 or qx2 < x1 or y2 < qy1 or qy2 < y1) return 0;
            if (qx1 <= x1 and x2 <= qx2 and qy1 <= y1 and y2 <= qy2) {
                return r - l;
            }
            auto [x, y] = p[m];
            int in = qx1 <= x and x <= qx2 and qy1 <= y and y <= qy2;
            return in + self(self, l, m) + self(self, m + 1, r);
        };
        return rec(rec, 0, p.size());
    }
};
