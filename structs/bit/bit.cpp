// Binary Indexed Tree: point update and prefix sum
struct bit {
    int n;
    vector<int> t;

    // a[0..n-1] = 0 | O(n) | S(n)
    bit(int n): n(n), t(n + 1) {}

    // a[i] += x | O(log n)
    void update(int i, int x) {
        for (i++; i <= n; i += i & -i) t[i] += x;
    }

    // a[0] + ... + a[i] | O(log n)
    int prefix(int i) {
        int s = 0;
        for (i++; i > 0; i -= i & -i) s += t[i];
        return s;
    }

    // a[i] >= 0 | min i with a[0] + ... + a[i] > k, or n | O(log n)
    int kth(int k) {
        int i = 0;
        for (int s = 1 << __lg(n); s > 0; s /= 2) {
            if (i + s <= n and t[i + s] <= k) i += s, k -= t[i];
        }
        return i;
    }
};
