// Dont Cares: [l, r] as blocks of fixed high bits and free low bits
// bit(i): -1 if bit i is free, else bit i O(1)
// contains(x): x in [low, high] O(1)
// count(i, b): number of x in [low, high] with bit i of x = b O(1)
// Note: blocks are disjoint and sorted, at most 2 per bit
struct pattern {
    int low, free;

    int high() const { return low | ((1LL << free) - 1); }
    int size() const { return 1LL << free; }
    int bit(int i) const { return i < free ? -1 : (low >> i) & 1; }
    bool contains(int x) const { return (x >> free) == (low >> free); }

    int count(int i, int b) const {
        if (i < free) return size() / 2;
        return bit(i) == b ? size() : 0;
    }
};

// decompose(l, r): 0 <= l <= r | blocks that cover exactly [l, r] O(log(r - l))
vector<pattern> decompose(int l, int r) {
    vector<pattern> p;
    while (l <= r) {
        int k = __lg(r - l + 1);
        if (l != 0) k = min<int>(k, __builtin_ctzll(l));
        p.push_back({l, k});
        l = p.back().high() + 1;
    }
    return p;
}
