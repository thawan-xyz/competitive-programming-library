// Mo 3D: ans[i] = answer on a[ql..qr] after qt updates | O(n^(5/3))
// Note: query {ql, qr, qt, i} | update {p, x} sets a[p] = x
// Note: fill cur, insert and remove
vector<int> mo_3d(vector<int> a, const vector<array<int, 4>> &q, vector<array<int, 2>> u) {
    int b = max<int>(1, pow(a.size(), 2.0 / 3));
    vector<array<int, 6>> s;
    for (auto [ql, qr, qt, i] : q) {
        s.push_back({ql / b, qr / b, qt, ql, qr, i});
    }
    sort(s.begin(), s.end());
    int cur = 0;
    auto insert = [&](int x) {};
    auto remove = [&](int x) {};
    int l = 0, r = -1, t = 0;
    auto apply = [&](int k) {
        auto &[p, x] = u[k];
        if (l <= p and p <= r) remove(a[p]);
        swap(a[p], x);
        if (l <= p and p <= r) insert(a[p]);
    };
    vector<int> ans(q.size());
    for (auto [bl, br, qt, ql, qr, i] : s) {
        while (t < qt) apply(t++);
        while (t > qt) apply(--t);
        while (l > ql) insert(a[--l]);
        while (r < qr) insert(a[++r]);
        while (l < ql) remove(a[l++]);
        while (r > qr) remove(a[r--]);
        ans[i] = cur;
    }
    return ans;
}
