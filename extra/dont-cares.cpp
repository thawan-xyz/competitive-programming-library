// Dont Cares: [l, r] as blocks of fixed high bits and free low bits
// Note: blocks are disjoint and sorted, at most 2 per bit
// Warn: 0 <= l <= r
struct pattern {
    int low, free;

    int high() const { return low | ((1LL << free) - 1); }

    int size() const { return 1LL << free; }

    // -1 if bit i is free, else bit i
    int bit(int i) const { return i < free ? -1 : (low >> i) & 1; }

    // x in [low, high]
    bool contains(int x) const { return (x >> free) == (low >> free); }

    // number of x in [low, high] with bit i of x = b
    int count(int i, int b) const {
        if (i < free) return size() / 2;
        return bit(i) == b ? size() : 0;
    }
};

// blocks that cover exactly [l, r] | O(log(r - l))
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
