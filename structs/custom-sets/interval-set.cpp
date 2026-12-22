// Interval Set: disjoint intervals, merging the ones that touch
// insert(l, r): cover [l, r] | O(log n) amortized
// remove(l, r): uncover [l, r] | O(log n) amortized
// contains(l, r): [l, r] is fully covered | O(log n)
// Note: total = covered length | discrete: [l, r] if true, else [l, r)
struct interval_set {
    static constexpr int inf = 2e18;

    int total = 0, off;
    set<pair<int, int>> s;

    interval_set(bool discrete): off(discrete) {}

    void insert(int l, int r) {
        r += off;
        auto it = s.lower_bound({l, l});
        if (it != s.begin() and prev(it)->second >= l) it--;
        while (it != s.end() and it->first <= r) {
            l = min(l, it->first), r = max(r, it->second);
            total -= it->second - it->first, it = s.erase(it);
        }
        s.insert({l, r}), total += r - l;
    }

    void remove(int l, int r) {
        r += off;
        auto it = s.lower_bound({l, l});
        if (it != s.begin() and prev(it)->second > l) it--;
        while (it != s.end() and it->first < r) {
            auto [a, b] = *it;
            total -= b - a, it = s.erase(it);
            if (a < l) s.insert({a, l}), total += l - a;
            if (b > r) s.insert({r, b}), total += b - r;
        }
    }

    bool contains(int l, int r) {
        auto it = s.upper_bound({l, inf});
        return it != s.begin() and prev(it)->second >= r + off;
    }
};

// Color Set: disjoint intervals [l, r], each one with a color
// erase(l, r): uncolor [l, r], returns the old intervals
// paint(l, r, c): color [l, r] with c, returns the old intervals
// contains(x): x is colored | O(log n)
// color(x): x is colored | color of x | O(log n)
// shift(k): x -> x + k | O(1)
// flip(c): x -> c - x, so flip(l + r) mirrors [l, r] | O(1)
// Note: erase and paint are O(log n) amortized
struct color_set {
    struct node { int l, r, color; };

    map<int, node> s;
    int sign = 1, offset = 0;

    int stored(int x) { return sign * (x - offset); }

    node real(node a) {
        int l = sign * a.l + offset, r = sign * a.r + offset;
        a.l = min(l, r), a.r = max(l, r);
        return a;
    }

    void split(int x) {
        auto it = s.lower_bound(x);
        if (it == s.begin()) return;
        node &a = (--it)->second;
        if (x <= a.r) {
            node b = a;
            b.l = x, a.r = x - 1;
            s[x] = b;
        }
    }

    vector<node> erase(int l, int r) {
        if (l > r) return {};
        int a = min(stored(l), stored(r)), b = max(stored(l), stored(r));
        split(a), split(b + 1);
        vector<node> removed;
        auto first = s.lower_bound(a), last = s.lower_bound(b + 1);
        for (auto it = first; it != last; ++it) {
            removed.push_back(real(it->second));
        }
        s.erase(first, last);
        if (sign == -1) reverse(removed.begin(), removed.end());
        return removed;
    }

    vector<node> paint(int l, int r, int c) {
        if (l > r) return {};
        vector<node> removed = erase(l, r);
        int a = min(stored(l), stored(r)), b = max(stored(l), stored(r));
        s[a] = {a, b, c};
        return removed;
    }

    bool contains(int x) {
        auto it = s.upper_bound(stored(x));
        return it != s.begin() and prev(it)->second.r >= stored(x);
    }

    int color(int x) {
        return prev(s.upper_bound(stored(x)))->second.color;
    }

    void shift(int k) { offset += k; }
    void flip(int c) { sign = -sign, offset = c - offset; }
};
