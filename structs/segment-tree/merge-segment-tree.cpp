// Merge Segment Tree: sparse segment trees over [low, high] that merge
// l + r: combines l and r, also joins two leaves and applies updates
// merge_segment_tree(low, high): positions [low, high], no trees O(1)
// update(p, i, x): a[i] += x in the tree p, returns its root O(log u)
// query(p, ql, qr): a[ql] + ... + a[qr] in the tree p O(log u)
// kth(p, k): k < cnt of p | min i with cnt of a[low..i] > k O(log u)
// merge(a, b): union of a and b, using their nodes O(n log u)
// Note: a tree is its root, 0 is the empty tree | u = high - low
// Note: node() is the identity | merge is O(n log u) over all calls
struct merge_segment_tree {
    struct node {
        int cnt = 0;

        node operator+(const node &r) const {
            const node &l = *this;
            return {l.cnt + r.cnt};
        }
    };

    int low, high;
    vector<node> t = {node()};
    vector<int> left = {0}, right = {0};

    merge_segment_tree(int low, int high): low(low), high(high) {}

    int make() {
        t.emplace_back(), left.push_back(0), right.push_back(0);
        return t.size() - 1;
    }

    void pull(int p) { t[p] = t[left[p]] + t[right[p]]; }

    int update(int p, int i, node x) {
        auto rec = [&](auto &self, int p, int l, int r) -> int {
            if (p == 0) p = make();
            if (l == r) return t[p] = t[p] + x, p;
            int m = l + (r - l) / 2;
            if (i <= m) left[p] = self(self, left[p], l, m);
            else right[p] = self(self, right[p], m + 1, r);
            return pull(p), p;
        };
        return rec(rec, p, low, high);
    }

    node query(int p, int ql, int qr) {
        auto rec = [&](auto &self, int p, int l, int r) -> node {
            if (p == 0 or qr < l or r < ql) return node();
            if (ql <= l and r <= qr) return t[p];
            int m = l + (r - l) / 2;
            node a = self(self, left[p], l, m);
            return a + self(self, right[p], m + 1, r);
        };
        return rec(rec, p, low, high);
    }

    int kth(int p, int k) {
        int l = low, r = high;
        while (l < r) {
            int m = l + (r - l) / 2, c = t[left[p]].cnt;
            if (k < c) p = left[p], r = m;
            else k -= c, p = right[p], l = m + 1;
        }
        return l;
    }

    int merge(int a, int b) {
        auto rec = [&](auto &self, int a, int b, int l, int r) -> int {
            if (a == 0 or b == 0) return a + b;
            if (l == r) return t[a] = t[a] + t[b], a;
            int m = l + (r - l) / 2;
            left[a] = self(self, left[a], left[b], l, m);
            right[a] = self(self, right[a], right[b], m + 1, r);
            return pull(a), a;
        };
        return rec(rec, a, b, low, high);
    }
};
