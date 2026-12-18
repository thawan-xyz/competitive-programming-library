// Line Container: dynamic convex hull trick for maximum
// Time: insert/query O(log N) | Space: O(N)
// Note: for min, change '<' to '>' in the first operator of line
struct line {
    mutable int a, b, last;

    bool operator<(const line &o) const {
        return tie(a, b) < tie(o.a, o.b);
    }

    bool operator<(int x) const {
        return last < x;
    }
};

struct line_container : multiset<line, less<>> {
    static constexpr int inf = 2e18;

    int floor(int n, int d) {
        return n / d - ((n ^ d) < 0 and n % d != 0);
    }

    bool intersect(iterator s, iterator t) {
        if (t == end()) return s->last = inf, false;
        if (s->a == t->a) s->last = -inf;
        else s->last = floor(t->b - s->b, s->a - t->a);
        return s->last >= t->last;
    }

    void insert(int a, int b) {
        auto cur = multiset::insert({a, b, 0});
        auto after = next(cur), before = cur;
        while (intersect(cur, after)) after = erase(after);
        if (before != begin() and intersect(--before, cur)) {
            intersect(before, cur = erase(cur));
        }
        while (before != begin()) {
            cur = before--;
            if (before->last < cur->last) break;
            intersect(before, erase(cur));
        }
    }

    int query(int x) {
        auto l = lower_bound(x);
        return l->a * x + l->b;
    }
};
