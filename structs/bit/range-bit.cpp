// Range BIT: range add and prefix sum
// range_bit(n): a[0..n-1] = 0 | O(n) | S(n)
// update(l, r, x): a[l..r] += x | O(log n)
// prefix(i): a[0] + ... + a[i] | O(log n)
// Warn: needs bit
struct range_bit {
    bit m, s;

    range_bit(int n): m(n + 1), s(n + 1) {}

    void update(int l, int r, int x) {
        m.update(l, x), m.update(r + 1, -x);
        s.update(l, x * (l - 1)), s.update(r + 1, -x * r);
    }

    int prefix(int i) { return i * m.prefix(i) - s.prefix(i); }
};
