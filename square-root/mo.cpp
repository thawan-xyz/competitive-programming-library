// Mo: ans[i] = answer on a[ql..qr] of query {ql, qr, i} | O(n sqrt(q))
// Note: fill cur, insert and remove
vector<int> mo(const vector<int> &a, const vector<array<int, 3>> &q) {
    auto hilbert = [&](int x, int y) {
        int h = 0;
        for (int s = 25; s >= 0; --s) {
            int rx = (x >> s) & 1, ry = (y >> s) & 1;
            h = (h << 2) | ((3 * rx) ^ ry);
            if (ry == 0) {
                x ^= -rx, y ^= -rx;
                swap(x, y);
            }
        }
        return h;
    };
    vector<array<int, 4>> s;
    for (auto [ql, qr, i] : q) s.push_back({hilbert(ql, qr), ql, qr, i});
    sort(s.begin(), s.end());
    int cur = 0;
    auto insert = [&](int x) {};
    auto remove = [&](int x) {};
    vector<int> ans(q.size());
    int l = 0, r = -1;
    for (auto [h, ql, qr, i] : s) {
        while (l > ql) insert(a[--l]);
        while (r < qr) insert(a[++r]);
        while (l < ql) remove(a[l++]);
        while (r > qr) remove(a[r--]);
        ans[i] = cur;
    }
    return ans;
}
