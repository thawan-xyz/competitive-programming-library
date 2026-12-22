// Sparse Segment Tree: lazy segment tree over a[low..high], persistent
// tag() and node() are identities | u = high - low + 1
// keep = true keeps old versions, each call creates O(log u) nodes
// v = root of the version to use, -1 = last | set, update -> new root
// sparse_segment_tree(low, high, keep): a[low..high] = node() | O(1)
// set(i, x, v): a[i] = x | O(log u) | S(log u)
// update(ql, qr, x, v): tag x on a[ql..qr] | O(log u) | S(log u)
// query(ql, qr, v): a[ql] + ... + a[qr] | O(log u)
// left(qr, x, v): max l with good(x) on a[l..qr], or low - 1 | O(log u)
// right(ql, x, v): min r with good(x) on a[ql..r], or high + 1 | O(log u)
struct sparse_segment_tree {
    struct tag {
        int x = 0;

        bool operator==(const tag &) const = default;
    };

    // a + b: combines a and b, with a on the left
    // apply(t, len): tag t on a node with len positions
    // good(x): once true on a[l..r], true on every larger range
    struct node {
        int sum = 0;
        tag lazy;
        int l = 0, r = 0;

        node operator+(const node &b) const {
            const node &a = *this;
            node c;
            c.sum = a.sum + b.sum;
            return c;
        }

        void apply(const tag &t, int len) {
            sum += t.x * len;
            lazy.x += t.x;
        }

        bool good(int x) const { return sum >= x; }
    };

    int low, high, root = 0;
    bool keep;
    vector<node> t = {node()};

    sparse_segment_tree(int low, int high, bool keep): low(low), high(high), keep(keep) {}

    int touch(int p) {
        if (p and not keep) return p;
        t.push_back(t[p]);
        return t.size() - 1;
    }

    void push(int p, int l, int r) {
        if (t[p].lazy == tag()) return;
        int m = l + (r - l) / 2;
        t[p].l = touch(t[p].l), t[p].r = touch(t[p].r);
        t[t[p].l].apply(t[p].lazy, m - l + 1);
        t[t[p].r].apply(t[p].lazy, r - m);
        t[p].lazy = tag();
    }

    void pull(int p) {
        node c = t[t[p].l] + t[t[p].r];
        c.l = t[p].l, c.r = t[p].r, t[p] = c;
    }

    int set(int i, const node &x, int v = -1) {
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            p = touch(p);
            if (l == r) return t[p] = x, p;
            push(p, l, r);
            int m = l + (r - l) / 2;
            if (i <= m) t[p].l = self(self, t[p].l, l, m);
            else t[p].r = self(self, t[p].r, m + 1, r);
            pull(p);
            return p;
        };
        return root = rec(rec, v < 0 ? root : v, low, high);
    }

    int update(int ql, int qr, const tag &x, int v = -1) {
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            if (qr < l or r < ql) return p;
            p = touch(p);
            if (ql <= l and r <= qr) return t[p].apply(x, r - l + 1), p;
            push(p, l, r);
            int m = l + (r - l) / 2;
            t[p].l = self(self, t[p].l, l, m);
            t[p].r = self(self, t[p].r, m + 1, r);
            pull(p);
            return p;
        };
        return root = rec(rec, v < 0 ? root : v, low, high);
    }

    node query(int ql, int qr, int v = -1) {
        auto rec = [&](auto &self, int p, int l, int r) -> node {
            if (qr < l or r < ql) return node();
            if (not p or (ql <= l and r <= qr)) return t[p];
            push(p, l, r);
            int m = l + (r - l) / 2;
            node a = self(self, t[p].l, l, m);
            return a + self(self, t[p].r, m + 1, r);
        };
        return rec(rec, v < 0 ? root : v, low, high);
    }

    int left(int qr, int x, int v = -1) {
        node acc;
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            if (qr < l) return l - 1;
            node c = t[p] + acc;
            if (r <= qr and not c.good(x)) return acc = c, l - 1;
            if (l == r) return l;
            push(p, l, r);
            int m = l + (r - l) / 2, i = self(self, t[p].r, m + 1, r);
            return i > m ? i : self(self, t[p].l, l, m);
        };
        return rec(rec, v < 0 ? root : v, low, high);
    }

    int right(int ql, int x, int v = -1) {
        node acc;
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            if (r < ql) return r + 1;
            node c = acc + t[p];
            if (ql <= l and not c.good(x)) return acc = c, r + 1;
            if (l == r) return l;
            push(p, l, r);
            int m = l + (r - l) / 2, i = self(self, t[p].l, l, m);
            return i <= m ? i : self(self, t[p].r, m + 1, r);
        };
        return rec(rec, v < 0 ? root : v, low, high);
    }
};
