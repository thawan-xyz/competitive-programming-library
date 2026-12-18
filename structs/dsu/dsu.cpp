struct dsu {
    vector<int> p;

    dsu(int n): p(n, -1) {}

    int find(int a) { return p[a] < 0 ? a : p[a] = find(p[a]); }
    int size(int a) { return -p[find(a)]; }

    bool unite(int a, int b) {
        if ((a = find(a)) == (b = find(b))) return false;
        if (p[a] > p[b]) swap(a, b);
        return p[a] += p[b], p[b] = a, true;
    }
};
