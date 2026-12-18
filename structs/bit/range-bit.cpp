struct range_bit {
    bit m, s;

    range_bit(int n): m(n + 1), s(n + 1) {}

    void update(int l, int r, int x) {
        m.update(l, x), m.update(r + 1, -x);
        s.update(l, x * (l - 1)), s.update(r + 1, -x * r);
    }

    int prefix(int i) { return i * m.prefix(i) - s.prefix(i); }
};
