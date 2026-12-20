// DnC Queries: ans[i] for each query {ql, qr, i} on a | O((n + q) log n)
// Note: suf[x] = a[x..m] and pre[x] = a[m + 1..x], for the middle m
// Warn: edit both sweeps and ans[i] = suf[ql] + pre[qr]
vector<int> dnc_queries(const vector<int> &a, vector<array<int, 3>> q) {
    int n = a.size();
    vector<int> suf(n + 1), pre(n + 1), ans(q.size());
    auto rec = [&](auto &self, int l, int r, span<array<int, 3>> s) -> void {
        if (l > r or s.empty()) return;
        int m = (l + r) / 2;
        suf[m + 1] = 0;
        for (int x = m; x >= l; --x) suf[x] = a[x] + suf[x + 1];
        pre[m] = 0;
        for (int x = m + 1; x <= r; ++x) pre[x] = pre[x - 1] + a[x];
        auto before = [&](auto &t) { return t[1] < m; };
        auto across = [&](auto &t) { return t[0] <= m; };
        auto first = partition(s.begin(), s.end(), before);
        auto last = partition(first, s.end(), across);
        for (auto [ql, qr, i] : span(first, last)) ans[i] = suf[ql] + pre[qr];
        self(self, l, m - 1, span(s.begin(), first));
        self(self, m + 1, r, span(last, s.end()));
    };
    rec(rec, 0, n - 1, q);
    return ans;
}
