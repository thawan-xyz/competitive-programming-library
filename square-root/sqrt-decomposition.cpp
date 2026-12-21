// Sqrt Decomposition: point set, range add and range sum
// sqrt_decomposition(v): a = v | O(n) | S(n)
// set(i, x): a[i] = x | O(sqrt(n))
// update(l, r, x): a[l..r] += x | O(sqrt(n))
// query(l, r): a[l] + ... + a[r] | O(sqrt(n))
struct sqrt_decomposition {
    int n, m;
    vector<int> arr, sum, lazy;

    int first(int b) { return b * m; }
    int last(int b) { return min(n, b * m + m) - 1; }

    sqrt_decomposition(const vector<int> &v): n(v.size()), arr(v) {
        m = max<int>(1, sqrt(n));
        sum.assign((n + m - 1) / m, 0);
        lazy.assign(sum.size(), 0);
        for (int b = 0; b < sum.size(); ++b) pull(b);
    }

    void pull(int b) {
        sum[b] = 0;
        for (int i = first(b); i <= last(b); ++i) sum[b] += arr[i];
    }

    void set(int i, int x) {
        int b = i / m;
        arr[i] = x - lazy[b];
        pull(b);
    }

    void update(int l, int r, int x) {
        int bl = l / m, br = r / m;
        if (bl == br) {
            for (int i = l; i <= r; ++i) arr[i] += x;
            sum[bl] += (r - l + 1) * x;
            return;
        }
        for (int b = bl + 1; b < br; ++b) lazy[b] += x;
        update(l, last(bl), x);
        update(first(br), r, x);
    }

    int query(int l, int r) {
        int bl = l / m, br = r / m, ans = 0;
        if (bl == br) {
            for (int i = l; i <= r; ++i) ans += arr[i];
            return ans + (r - l + 1) * lazy[bl];
        }
        for (int b = bl + 1; b < br; ++b) ans += sum[b] + lazy[b] * m;
        return ans + query(l, last(bl)) + query(first(br), r);
    }
};
