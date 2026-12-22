// Treap: array a with insert, remove, set, move, reverse and range ops
// treap(v): a = v | O(n log n) | S(n)
// insert(i, x): x enters at position i | O(log n)
// remove(l, r): a[l..r] leaves the array | O(log n)
// set(i, x): a[i] = x | O(log n)
// move(l, r, k): a[l..r] goes to position k of the rest | O(log n)
// reverse(l, r): a[l..r] is reversed | O(log n)
// update(l, r, x): tag x on a[l..r] | O(log n)
// query(l, r): a[l] + ... + a[r] | O(log n)
// less(x): a sorted | number of elements < x | O(log n)
struct treap {
    struct tag {
        int x = 0;

        bool operator==(const tag &) const = default;
    };

    // pull(l, r): node of the subtree from l, this element and r
    // apply(t): tag t on the whole subtree of this node
    struct node {
        int val = 0, sum = 0;
        tag lazy;

        void pull(const node &l, const node &r) {
            sum = l.sum + val + r.sum;
        }

        void apply(const tag &t) {
            val += t.x, sum += t.x * size;
            lazy.x += t.x;
        }

        int pri = 0, size = 0, l = 0, r = 0;
        bool rev = false;
    };

    int root = 0;
    vector<node> t = {node()};

    treap(const vector<int> &v = {}) {
        for (int x : v) root = merge(root, make(x));
    }

    void pull(int n) {
        node &a = t[n];
        a.size = t[a.l].size + 1 + t[a.r].size;
        a.pull(t[a.l], t[a.r]);
    }

    int make(int x) {
        static auto now = chrono::steady_clock::now().time_since_epoch();
        static mt19937 rng(now.count());
        t.push_back({x}), t.back().pri = rng();
        pull(t.size() - 1);
        return t.size() - 1;
    }

    void flip(int n) {
        if (n != 0) swap(t[n].l, t[n].r), t[n].rev ^= 1;
    }

    void push(int n) {
        node &a = t[n];
        if (a.rev) flip(a.l), flip(a.r), a.rev = false;
        if (a.lazy == tag()) return;
        for (int c : {a.l, a.r}) if (c != 0) t[c].apply(a.lazy);
        a.lazy = tag();
    }

    array<int, 2> split(int n, int k) {
        if (n == 0) return {0, 0};
        push(n);
        int s = t[t[n].l].size;
        if (k <= s) {
            auto [a, b] = split(t[n].l, k);
            t[n].l = b, pull(n);
            return {a, n};
        }
        auto [a, b] = split(t[n].r, k - s - 1);
        t[n].r = a, pull(n);
        return {n, b};
    }

    int merge(int a, int b) {
        if (a == 0 or b == 0) return a | b;
        if (t[a].pri > t[b].pri) {
            push(a), t[a].r = merge(t[a].r, b), pull(a);
            return a;
        }
        push(b), t[b].l = merge(a, t[b].l), pull(b);
        return b;
    }

    array<int, 3> split3(int l, int r) {
        auto [a, b] = split(root, l);
        auto [m, c] = split(b, r - l + 1);
        return {a, m, c};
    }

    void merge3(int a, int m, int c) { root = merge(merge(a, m), c); }

    void insert(int i, int x) {
        auto [a, b] = split(root, i);
        merge3(a, make(x), b);
    }

    void remove(int l, int r) {
        auto [a, m, c] = split3(l, r);
        root = merge(a, c);
    }

    void set(int i, int x) {
        auto [a, m, c] = split3(i, i);
        t[m].val = x, pull(m), merge3(a, m, c);
    }

    void move(int l, int r, int k) {
        auto [a, m, c] = split3(l, r);
        auto [d, e] = split(merge(a, c), k);
        merge3(d, m, e);
    }

    void reverse(int l, int r) {
        auto [a, m, c] = split3(l, r);
        flip(m), merge3(a, m, c);
    }

    void update(int l, int r, const tag &x) {
        auto [a, m, c] = split3(l, r);
        t[m].apply(x), merge3(a, m, c);
    }

    node query(int l, int r) {
        auto [a, m, c] = split3(l, r);
        node q = t[m];
        merge3(a, m, c);
        return q;
    }

    int less(int x) {
        int i = 0, n = root;
        while (n != 0) {
            push(n);
            if (t[n].val >= x) n = t[n].l;
            else i += t[t[n].l].size + 1, n = t[n].r;
        }
        return i;
    }
};
