// Range BIT: range add and prefix sum
// Warn: needs BIT
struct range_bit {
    bit m, s;

    // a[0..n-1] = 0 | O(n) | S(n)
    range_bit(int n): m(n + 1), s(n + 1) {}

    // a[l..r] += x | O(log n)
    void update(int l, int r, int x) {
        m.update(l, x), m.update(r + 1, -x);
        s.update(l, x * (l - 1)), s.update(r + 1, -x * r);
    }

    // a[0] + ... + a[i] | O(log n)
    int prefix(int i) { return i * m.prefix(i) - s.prefix(i); }
};
