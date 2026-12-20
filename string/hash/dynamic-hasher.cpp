// Dynamic Hasher: hash of any substring of s, with point set
// Warn: needs info and base from hasher
struct dynamic_hasher {
    int n;
    vector<info> t;

    // hashes of s | O(n) | S(n)
    dynamic_hasher(const string &s): n(s.size()), t(2 * n) {
        for (int i = 0; i < n; ++i) t[n + i] = {1, s[i], s[i], base};
        for (int i = n - 1; i > 0; --i) t[i] = t[2 * i] + t[2 * i + 1];
    }

    // s[i] = c | O(log n)
    void update(int i, char c) {
        t[i += n] = {1, c, c, base};
        for (i /= 2; i > 0; i /= 2) t[i] = t[2 * i] + t[2 * i + 1];
    }

    // info of s[l..r] | O(log n)
    info query(int l, int r) {
        info a, b;
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) a = a + t[l++];
            if (r & 1) b = t[--r] + b;
        }
        return a + b;
    }
};
