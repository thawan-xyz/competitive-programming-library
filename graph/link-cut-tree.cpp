// Link-Cut Tree: dynamic forest with link, cut and path queries
// link_cut_tree(a): value of i = a[i], no edges | O(n) | S(n)
// make_root(a): a becomes the root of its tree | O(log n)
// find_root(a): root of the tree of a | O(log n)
// link(a, b): edge a - b, if a and b are not connected | O(log n)
// cut(a, b): remove the edge a - b, if it exists | O(log n)
// connected(a, b): a and b are in the same tree | O(log n)
// lca(a, b): lca for the current root, or 0 if not connected | O(log n)
// set(a, x): value of a = x | O(log n)
// update(a, b, x): tag x on the path a - b | O(log n)
// query(a, b): node of the path a - b | O(log n)
// Note: edit only tag and node | every O(log n) is amortized
// Warn: vertices 1..n, a[0] is ignored | update and query reroot at a
struct link_cut_tree {
    // tag() is the identity
    struct tag {
        int x = 0;

        bool operator==(const tag &) const = default;
    };

    // pull(l, r): l + val + r, with l on the left
    // apply(t): tag t on a node with size positions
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

        int size = 0, p = 0;
        array<int, 2> c = {0, 0};
        bool rev = false;
    };

    vector<node> t;

    link_cut_tree(const vector<int> &a): t(a.size()) {
        for (int i = 1; i < a.size(); ++i) t[i].val = a[i], pull(i);
    }

    void pull(int n) {
        node &a = t[n];
        a.size = t[a.c[0]].size + 1 + t[a.c[1]].size;
        a.pull(t[a.c[0]], t[a.c[1]]);
    }

    void flip(int n) {
        if (n != 0) swap(t[n].c[0], t[n].c[1]), t[n].rev ^= 1;
    }

    void push(int n) {
        node &a = t[n];
        if (a.rev) flip(a.c[0]), flip(a.c[1]), a.rev = false;
        if (a.lazy == tag()) return;
        for (int c : a.c) if (c != 0) t[c].apply(a.lazy);
        a.lazy = tag();
    }

    bool is_root(int n) {
        int p = t[n].p;
        return t[p].c[0] != n and t[p].c[1] != n;
    }

    void rotate(int n) {
        int p = t[n].p, g = t[p].p, d = t[p].c[1] == n;
        int b = t[n].c[d ^ 1];
        if (not is_root(p)) t[g].c[t[g].c[1] == p] = n;
        t[n].p = g, t[p].c[d] = b, t[n].c[d ^ 1] = p, t[p].p = n;
        if (b != 0) t[b].p = p;
        pull(p), pull(n);
    }

    void splay(int n) {
        static vector<int> s;
        s = {n};
        for (int a = n; not is_root(a); a = t[a].p) s.push_back(t[a].p);
        while (s.size()) push(s.back()), s.pop_back();
        while (not is_root(n)) {
            int p = t[n].p, g = t[p].p;
            bool zigzig = (t[g].c[1] == p) == (t[p].c[1] == n);
            if (not is_root(p)) rotate(zigzig ? p : n);
            rotate(n);
        }
    }

    int access(int a) {
        int last = 0;
        for (int x = a; x != 0; x = t[x].p) {
            splay(x), t[x].c[1] = last, pull(x), last = x;
        }
        splay(a);
        return last;
    }

    void make_root(int a) { access(a), flip(a); }

    int find_root(int a) {
        access(a);
        while (t[a].c[0] != 0) push(a), a = t[a].c[0];
        splay(a);
        return a;
    }

    void link(int a, int b) {
        make_root(a);
        if (find_root(b) != a) t[a].p = b;
    }

    void cut(int a, int b) {
        make_root(a), access(b);
        if (t[b].c[0] != a or t[a].c[1] != 0) return;
        t[b].c[0] = t[a].p = 0, pull(b);
    }

    bool connected(int a, int b) {
        return find_root(a) == find_root(b);
    }

    int lca(int a, int b) {
        if (not connected(a, b)) return 0;
        access(a);
        return access(b);
    }

    void set(int a, int x) { access(a), t[a].val = x, pull(a); }

    void update(int a, int b, const tag &x) {
        make_root(a), access(b), t[b].apply(x);
    }

    node query(int a, int b) {
        make_root(a), access(b);
        return t[b];
    }
};
