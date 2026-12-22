// Cover Tree: length covered by intervals, or an odd number of times
// cover_tree(x, odd): x sorted | cnt = 0 | O(n) | S(n)
// update(l, r, k): cnt += k on [x[l], x[r]) | O(log n)
// query(): length with cnt > 0, or with cnt odd if odd | O(1)
struct cover_tree {
    int n;
    bool odd;
    vector<int> len, cnt, cov;

    cover_tree(const vector<int> &x, bool odd): n(x.size() - 1), odd(odd) {
        len = cnt = cov = vector<int>(2 * n);
        for (int i = 0; i < n; ++i) len[n + i] = x[i + 1] - x[i];
        for (int i = n - 1; i > 0; --i) len[i] = len[2 * i] + len[2 * i + 1];
    }

    void pull(int i) {
        int child = i < n ? cov[2 * i] + cov[2 * i + 1] : 0;
        if (not odd) cov[i] = cnt[i] > 0 ? len[i] : child;
        else cov[i] = cnt[i] & 1 ? len[i] - child : child;
    }

    void update(int l, int r, int k) {
        for (int i = l + n, j = r + n; i < j; i >>= 1, j >>= 1) {
            if (i & 1) cnt[i] += k, pull(i++);
            if (j & 1) cnt[--j] += k, pull(j);
        }
        for (int i = (l + n) >> 1; i > 0; i >>= 1) pull(i);
        for (int i = (r - 1 + n) >> 1; i > 0; i >>= 1) pull(i);
    }

    int query() { return cov[1]; }
};
