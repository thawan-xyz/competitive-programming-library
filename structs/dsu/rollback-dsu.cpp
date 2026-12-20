// Rollback DSU: dsu that can undo the last unites
// Note: c = number of sets | to go back, rollback while state() > t
struct rollback_dsu {
    int c;
    vector<int> p, s, h;

    // sets {0}, {1}, ..., {n - 1} | O(n) | S(n)
    rollback_dsu(int n): c(n), p(n), s(n, 1) {
        iota(p.begin(), p.end(), 0);
    }

    // root of the set of a | O(log n)
    int find(int a) {
        while (p[a] != a) a = p[a];
        return a;
    }

    // joins the sets of a and b, false if already joined | O(log n)
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return h.push_back(-1), false;
        if (s[a] < s[b]) swap(a, b);
        p[b] = a, s[a] += s[b], c--;
        h.push_back(b);
        return true;
    }

    // undoes the last unite | O(1)
    void rollback() {
        int b = h.back();
        h.pop_back();
        if (b == -1) return;
        int a = p[b];
        p[b] = b, s[a] -= s[b], c++;
    }

    // number of unites not undone | O(1)
    int state() { return h.size(); }
};
