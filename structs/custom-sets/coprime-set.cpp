// Coprime Set: multiset of numbers from 1 to n - 1 that answers how many of its numbers are coprime to x
// Time: O(n log log n) build, O(2^k + log x) per insert, remove and query, k the distinct primes of x | Space: O(n)
// Note: inclusion-exclusion on the squarefree divisors d of x, cnt[d] counts the multiples of d | k <= 8 up to 1e7
struct coprime_set {
    vector<int> spf, cnt;
    vector<vector<pair<int, int>>> div;

    coprime_set(int n) : spf(n), cnt(n), div(n) {
        for (int i = 2; i < n; ++i) if (spf[i] == 0) {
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
            for (int i = div[x].size() - 1; i >= 0; --i) div[x].push_back({div[x][i].first * p, -div[x][i].second});
        }
    }

    void insert(int x) {
        divisors(x);
        for (auto [d, mu] : div[x]) cnt[d]++;
    }

    void remove(int x) {
        divisors(x);
        for (auto [d, mu] : div[x]) cnt[d]--;
    }

    int query(int x) {
        divisors(x);
        int qtd = 0;
        for (auto [d, mu] : div[x]) qtd += mu * cnt[d];
        return qtd;
    }
};
