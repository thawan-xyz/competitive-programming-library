// Range Set: bitset optimized for range updates and queries
// Time: O(N/64) per operation | Space: O(N/64)
// Note: uint = uint64_t (unsigned long long)
struct range_set {
    int n;
    vector<uint> d;

    range_set(int n): n(n), d((n + 63) / 64) {}

    uint from(int i) { return ~0ULL << (i & 63); }
    uint until(int i) { return ~0ULL >> (63 - (i & 63)); }

    uint mask(int k, int l, int r) {
        uint m = ~0ULL;
        if (k == l >> 6) m &= from(l);
        if (k == r >> 6) m &= until(r);
        return m;
    }

    void update(int l, int r, bool on) {
        for (int k = l >> 6; k <= r >> 6; ++k) {
            uint m = mask(k, l, r);
            d[k] = on ? d[k] | m : d[k] & ~m;
        }
    }

    int count(int l, int r) {
        int c = 0;
        for (int k = l >> 6; k <= r >> 6; ++k) {
            c += __builtin_popcountll(d[k] & mask(k, l, r));
        }
        return c;
    }

    bool empty() { return count(0, n - 1) == 0; }

    int prev(int i) {
        for (int k = i >> 6; k >= 0; --k, i = 63) {
            uint m = d[k] & until(i);
            if (m) return (k << 6) + 63 - __builtin_clzll(m);
        }
        return n;
    }

    int next(int i) {
        for (int k = i >> 6; k < d.size(); ++k, i = 0) {
            uint m = d[k] & from(i);
            if (m) return (k << 6) + __builtin_ctzll(m);
        }
        return n;
    }

    int segments() {
        int s = 0;
        for (int k = 0; k < d.size(); ++k) {
            s += __builtin_popcountll(d[k] >> 1 & ~d[k]);
            if (d[k] & 1 and (k == 0 or d[k - 1] >> 63 == 0)) s++;
        }
        return s;
    }
};
