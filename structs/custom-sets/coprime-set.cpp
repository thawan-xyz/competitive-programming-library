// Coprime Set: multiset of numbers in [1, n) that counts coprimes to x
// Note: k = distinct primes of x
struct coprime_set {
    vector<int> spf, cnt;
    vector<vector<pair<int, int>>> div;

    // s = {} | O(n log log n) | S(n)
    coprime_set(int n): spf(n), cnt(n), div(n) {
        for (int i = 2; i < n; ++i) {
            if (spf[i] != 0) continue;
            for (int j = i; j < n; j += i) if (spf[j] == 0) spf[j] = i;
        }
    }

    void divisors(int x) {
        if (div[x].size()) return;
        div[x] = {{1, 1}};
        int y = x;
        while (y > 1) {
            int p = spf[y];
            while (y % p == 0) y /= p;
            for (int i = div[x].size() - 1; i >= 0; --i) {
                auto [d, mu] = div[x][i];
                div[x].push_back({d * p, -mu});
            }
        }
    }

    // add one x | O(2^k + log x)
    void insert(int x) {
        divisors(x);
        for (auto [d, mu] : div[x]) cnt[d]++;
    }

    // x in s | remove one x | O(2^k + log x)
    void remove(int x) {
        divisors(x);
        for (auto [d, mu] : div[x]) cnt[d]--;
    }

    // number of y in s with gcd(x, y) = 1 | O(2^k + log x)
    int query(int x) {
        divisors(x);
        int ans = 0;
        for (auto [d, mu] : div[x]) ans += mu * cnt[d];
        return ans;
    }
};
