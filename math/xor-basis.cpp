// XOR Basis: reduced basis of the inserted numbers, for subset xors
// insert(x): adds x, false if x is already a subset xor
// contains(x): x = xor of some subset
// max(x): max of x ^ s over the subset xors s
// kth(k): k-th smallest distinct subset xor
// [k]: k-th smallest of the 2^n subset xors, with repeats
// ways(x): number of subsets with xor x, % mod
// Note: every function is O(bits^2 / 64)
// Note: basis[i] has highest bit i | results are bitsets
// Warn: ways needs mod and mod_pow | kth needs k < 2^r
template <int bits>
struct xor_basis {
    int n = 0, r = 0;
    vector<bitset<bits>> basis = vector<bitset<bits>>(bits);

    bool insert(bitset<bits> x) {
        n++;
        for (int i = bits - 1; i >= 0; --i) if (x[i]) x ^= basis[i];
        if (x.none()) return false;
        int p = bits - 1;
        while (not x[p]) p--;
        for (int i = p + 1; i < bits; ++i) if (basis[i][p]) basis[i] ^= x;
        basis[p] = x, r++;
        return true;
    }

    bool contains(bitset<bits> x) {
        for (int i = bits - 1; i >= 0; --i) if (x[i]) x ^= basis[i];
        return x.none();
    }

    bitset<bits> max(bitset<bits> x = {}) {
        for (int i = bits - 1; i >= 0; --i) if (not x[i]) x ^= basis[i];
        return x;
    }

    bitset<bits> kth(bitset<bits> k) {
        bitset<bits> x;
        for (int i = 0, j = 0; i < bits; ++i) {
            if (basis[i][i] and k[j++]) x ^= basis[i];
        }
        return x;
    }

    bitset<bits> operator[](int k) {
        return kth(n - r >= 63 ? 0 : k >> (n - r));
    }

    int ways(bitset<bits> x) {
        return contains(x) ? mod_pow(2, n - r, mod) : 0;
    }
};
