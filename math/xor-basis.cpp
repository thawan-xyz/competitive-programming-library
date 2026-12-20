// XOR Basis: reduced basis of the inserted numbers, for subset xors
// Note: basis[i] has highest bit i | results are bitsets
// Warn: ways needs mod and mod pow | kth needs k < 2^r
template<int bits>
struct xor_basis {
    int n = 0, r = 0;
    vector<bitset<bits>> basis = vector<bitset<bits>>(bits);

    // adds x, false if x is already a subset xor | O(bits^2 / 64)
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

    // x = xor of some subset | O(bits^2 / 64)
    bool contains(bitset<bits> x) {
        for (int i = bits - 1; i >= 0; --i) if (x[i]) x ^= basis[i];
        return x.none();
    }

    // max of x ^ s over the subset xors s | O(bits^2 / 64)
    bitset<bits> max(bitset<bits> x = {}) {
        for (int i = bits - 1; i >= 0; --i) if (not x[i]) x ^= basis[i];
        return x;
    }

    // k-th smallest distinct subset xor | O(bits^2 / 64)
    bitset<bits> kth(bitset<bits> k) {
        bitset<bits> x;
        for (int i = 0, j = 0; i < bits; ++i) {
            if (basis[i][i] and k[j++]) x ^= basis[i];
        }
        return x;
    }

    // k-th smallest of the 2^n subset xors, with repeats | O(bits^2 / 64)
    bitset<bits> operator[](int k) {
        return kth(n - r >= 63 ? 0 : k >> (n - r));
    }

    // number of subsets with xor x, % mod | O(bits^2 / 64)
    int ways(bitset<bits> x) {
        return contains(x) ? mod_pow(2, n - r, mod) : 0;
    }
};
