// Rollback DSU: dsu that can undo the last unites
// rollback_dsu(n): sets {0}, {1}, ..., {n - 1} | O(n) | S(n)
// find(a): root of the set of a | O(log n)
// unite(a, b): joins a and b, false if already joined | O(log n)
// rollback(): undoes the last unite | O(1)
// state(): number of unites not undone | O(1)
// Note: c = number of sets | to go back, rollback while state() > t
struct rollback_dsu {
    int c;
    vector<int> p, s, h;

    rollback_dsu(int n): c(n), p(n), s(n, 1) {
        iota(p.begin(), p.end(), 0);
    }

    int find(int a) {
        while (p[a] != a) a = p[a];
        return a;
    }

    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return h.push_back(-1), false;
        if (s[a] < s[b]) swap(a, b);
        p[b] = a, s[a] += s[b], c--;
        h.push_back(b);
        return true;
    }

    void rollback() {
        int b = h.back();
        h.pop_back();
        if (b == -1) return;
        int a = p[b];
        p[b] = b, s[a] -= s[b], c++;
    }

    int state() { return h.size(); }
};
