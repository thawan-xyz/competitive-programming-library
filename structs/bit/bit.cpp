struct bit {
    int n;
    vector<int> t;

    bit(int n): n(n), t(n + 1) {}

    void update(int i, int x) {
        for (i++; i <= n; i += i & -i) t[i] += x;
    }

    int prefix(int i) {
        int s = 0;
        for (i++; i > 0; i -= i & -i) s += t[i];
        return s;
    }

    int kth(int k) {
        int i = 0;
        for (int s = 1 << __lg(n); s > 0; s /= 2) {
            if (i + s <= n and t[i + s] <= k) i += s, k -= t[i];
        }
        return i;
    }
};
