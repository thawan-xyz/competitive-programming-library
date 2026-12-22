// Wavelet Matrix: array a with k-th smallest and counts in ranges
// wavelet_matrix(v): a = v | O(n log n) | S(n log n)
// kth(l, r, k): k-th smallest of a[l..r], 0-indexed | O(log n)
// less_equal(l, r, x): number of i in [l, r] with a[i] <= x | O(log n)
struct wavelet_matrix {
    int n, log;
    vector<int> vals, zeros;
    vector<vector<int>> pref;

    wavelet_matrix(vector<int> v): n(v.size()), vals(v) {
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        for (int &x : v) x = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
        log = bit_width(vals.size() - 1);
        zeros.resize(log);
        pref.assign(log, vector<int>(n + 1));
        for (int b = log - 1; b >= 0; --b) {
            for (int i = 0; i < n; ++i) pref[b][i + 1] = pref[b][i] + !(v[i] >> b & 1);
            auto zero = [&](int x) { return !(x >> b & 1); };
            zeros[b] = stable_partition(v.begin(), v.end(), zero) - v.begin();
        }
    }

    int kth(int l, int r, int k) {
        int x = 0;
        r++;
        for (int b = log - 1; b >= 0; --b) {
            int zl = pref[b][l], zr = pref[b][r];
            if (k < zr - zl) l = zl, r = zr;
            else x |= 1 << b, k -= zr - zl, l += zeros[b] - zl, r += zeros[b] - zr;
        }
        return vals[x];
    }

    int less_equal(int l, int r, int x) {
        int t = upper_bound(vals.begin(), vals.end(), x) - vals.begin(), c = 0;
        if (t == (1 << log)) return r - l + 1;
        r++;
        for (int b = log - 1; b >= 0; --b) {
            int zl = pref[b][l], zr = pref[b][r];
            if (t >> b & 1) c += zr - zl, l += zeros[b] - zl, r += zeros[b] - zr;
            else l = zl, r = zr;
        }
        return c;
    }
};
