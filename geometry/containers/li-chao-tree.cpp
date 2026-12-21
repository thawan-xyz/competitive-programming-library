// Li Chao Tree: max of lines and segments a x + b at a point x
// li_chao_tree(low, high): x in [low, high], no lines | O(1)
// insert_segment(a, b, ql, qr): add a x + b on [ql, qr] | O(log^2 u)
// insert_line(a, b): add a x + b | O(log u)
// query(x): max of the lines at x, or -inf | O(log u)
// Note: u = high - low | for min, insert (-a, -b) and take -query(x)
struct li_chao_tree {
    static constexpr int inf = 2e18;

    struct line {
        int a, b;

        int operator()(int x) const { return a * x + b; }
    };

    struct node {
        line f = {0, -inf};
        int l = 0, r = 0;
    };

    int low, high;
    vector<node> t = {node(), node()};

    li_chao_tree(int low, int high): low(low), high(high) {}

    int make() {
        t.emplace_back();
        return t.size() - 1;
    }

    void insert_segment(int a, int b, int ql, int qr) {
        auto down = [&](auto &self, line f, int p, int l, int r) -> int {
            if (p == 0) p = make();
            int m = l + (r - l) / 2;
            bool left = f(l) > t[p].f(l), middle = f(m) > t[p].f(m);
            if (middle) swap(f, t[p].f);
            if (l == r) return p;
            if (left != middle) t[p].l = self(self, f, t[p].l, l, m);
            else t[p].r = self(self, f, t[p].r, m + 1, r);
            return p;
        };
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            if (p == 0) p = make();
            if (ql <= l and r <= qr) return down(down, {a, b}, p, l, r);
            int m = l + (r - l) / 2;
            if (ql <= m) t[p].l = self(self, t[p].l, l, m);
            if (qr > m) t[p].r = self(self, t[p].r, m + 1, r);
            return p;
        };
        rec(rec, 1, low, high);
    }

    void insert_line(int a, int b) { insert_segment(a, b, low, high); }

    int query(int x) {
        int y = -inf, p = 1, l = low, r = high;
        while (p != 0) {
            y = max(y, t[p].f(x));
            int m = l + (r - l) / 2;
            if (x <= m) p = t[p].l, r = m;
            else p = t[p].r, l = m + 1;
        }
        return y;
    }
};
