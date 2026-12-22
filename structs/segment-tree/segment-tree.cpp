// Segment Tree: range update and range query with lazy propagation
// segment_tree(n): a[0..n-1] = node() | O(n) | S(n)
// build(v): a = v | O(n)
// set(i, x): a[i] = x | O(log n)
// update(ql, qr, x): tag x on a[ql..qr] | O(log n)
// query(ql, qr): a[ql] + ... + a[qr] | O(log n)
// left(qr, x): max l with good(x) on a[l..qr], or -1 | O(log n)
// right(ql, x): min r with good(x) on a[ql..r], or n | O(log n)
// Warn: tag() and node() are identities
struct segment_tree {
    struct tag {
        int x = 0;

        bool operator==(const tag &) const = default;
    };

    // l + r: combines l and r, with l on the left
    // apply(t, len): tag t on a node with len positions
    // good(x): once true on a[l..r], true on every larger range
    struct node {
        int sum = 0;
        tag lazy;

        node operator+(const node &r) const {
            const node &l = *this;
            node m;
            m.sum = l.sum + r.sum;
            return m;
        }

        void apply(const tag &t, int len) {
            sum += t.x * len;
            lazy.x += t.x;
        }

        bool good(int x) const { return sum >= x; }
    };

    int n;
    vector<node> t;

    segment_tree(int n): n(n), t(4 * n) {}

    void push(int p, int l, int r) {
        if (t[p].lazy == tag()) return;
        int m = (l + r) / 2;
        t[2 * p].apply(t[p].lazy, m - l + 1);
        t[2 * p + 1].apply(t[p].lazy, r - m);
        t[p].lazy = tag();
    }

    void pull(int p) { t[p] = t[2 * p] + t[2 * p + 1]; }

    void build(const vector<node> &v) {
        auto rec = [&](auto &self, int p, int l, int r) -> void {
            if (l == r) return void(t[p] = v[l]);
            int m = (l + r) / 2;
            self(self, 2 * p, l, m), self(self, 2 * p + 1, m + 1, r);
            pull(p);
        };
        rec(rec, 1, 0, n - 1);
    }

    void set(int i, const node &x) {
        auto rec = [&](auto &self, int p, int l, int r) -> void {
            if (l == r) return void(t[p] = x);
            push(p, l, r);
            int m = (l + r) / 2;
            if (i <= m) self(self, 2 * p, l, m);
            else self(self, 2 * p + 1, m + 1, r);
            pull(p);
        };
        rec(rec, 1, 0, n - 1);
    }

    void update(int ql, int qr, const tag &x) {
        auto rec = [&](auto &self, int p, int l, int r) -> void {
            if (qr < l or r < ql) return;
            if (ql <= l and r <= qr) return t[p].apply(x, r - l + 1);
            push(p, l, r);
            int m = (l + r) / 2;
            self(self, 2 * p, l, m), self(self, 2 * p + 1, m + 1, r);
            pull(p);
        };
        rec(rec, 1, 0, n - 1);
    }

    node query(int ql, int qr) {
        auto rec = [&](auto &self, int p, int l, int r) -> node {
            if (qr < l or r < ql) return node();
            if (ql <= l and r <= qr) return t[p];
            push(p, l, r);
            int m = (l + r) / 2;
            node a = self(self, 2 * p, l, m);
            return a + self(self, 2 * p + 1, m + 1, r);
        };
        return rec(rec, 1, 0, n - 1);
    }

    int left(int qr, int x) {
        node acc;
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            if (qr < l) return l - 1;
            node c = t[p] + acc;
            if (r <= qr and not c.good(x)) return acc = c, l - 1;
            if (l == r) return l;
            push(p, l, r);
            int m = (l + r) / 2, i = self(self, 2 * p + 1, m + 1, r);
            return i > m ? i : self(self, 2 * p, l, m);
        };
        return rec(rec, 1, 0, n - 1);
    }

    int right(int ql, int x) {
        node acc;
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            if (r < ql) return r + 1;
            node c = acc + t[p];
            if (ql <= l and not c.good(x)) return acc = c, r + 1;
            if (l == r) return l;
            push(p, l, r);
            int m = (l + r) / 2, i = self(self, 2 * p, l, m);
            return i <= m ? i : self(self, 2 * p + 1, m + 1, r);
        };
        return rec(rec, 1, 0, n - 1);
    }
};
