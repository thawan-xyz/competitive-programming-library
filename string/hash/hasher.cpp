// Hasher: hash of any substring of s and of its reverse
const int mod = (1LL << 61) - 1;
using mint = mod_int<mod>;

const mint base = [] {
    auto now = chrono::steady_clock::now().time_since_epoch();
    mt19937_64 rng(now.count());
    return uniform_int_distribution<int>(256, mod - 1)(rng);
}();

struct info {
    int len = 0;
    mint norm = 0, rev = 0, pow = 1;

    // same length and same hash
    bool operator==(const info &o) const {
        return len == o.len and norm.v == o.norm.v;
    }

    // info of the concatenation, with this on the left
    info operator+(const info &o) const {
        mint h = norm * o.pow + o.norm, r = o.rev * pow + rev;
        return {len + o.len, h, r, pow * o.pow};
    }
};

struct hasher {
    vector<mint> pre, suf, pows;

    // hashes of the prefixes and suffixes of s | O(n) | S(n)
    hasher(const string &s) {
        int n = s.size();
        pre.assign(n + 1, 0), suf.assign(n + 1, 0), pows.assign(n + 1, 1);
        for (int i = 0; i < n; ++i) {
            pre[i + 1] = pre[i] * base + s[i];
            suf[n - 1 - i] = suf[n - i] * base + s[n - 1 - i];
            pows[i + 1] = pows[i] * base;
        }
    }

    // info of s[l..r] | O(1)
    info query(int l, int r) {
        mint p = pows[r - l + 1];
        return {r - l + 1, pre[r + 1] - pre[l] * p, suf[l] - suf[r + 1] * p, p};
    }
};
