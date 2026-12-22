// Line Container: max of lines a x + b at a point x
// insert(a, b): add a x + b O(log n)
// query(x): not empty | max of the lines at x O(log n)
// Note: insert is amortized | for min, insert (-a, -b) and take -query(x)
struct line_container {
    static constexpr int inf = 2e18;

    struct line {
        mutable int a, b, last;

        bool operator<(const line &o) const {
            return tie(a, b) < tie(o.a, o.b);
        }

        bool operator<(int x) const { return last < x; }
    };

    multiset<line, less<>> s;

    int floor(int n, int d) {
        return n / d - ((n ^ d) < 0 and n % d != 0);
    }

    bool intersect(auto x, auto y) {
        if (y == s.end()) return x->last = inf, false;
        if (x->a == y->a) x->last = -inf;
        else x->last = floor(y->b - x->b, x->a - y->a);
        return x->last >= y->last;
    }

    void insert(int a, int b) {
        auto cur = s.insert({a, b, 0});
        auto after = next(cur), before = cur;
        while (intersect(cur, after)) after = s.erase(after);
        if (before != s.begin() and intersect(--before, cur)) {
            intersect(before, cur = s.erase(cur));
        }
        while (before != s.begin()) {
            cur = before--;
            if (before->last < cur->last) break;
            intersect(before, s.erase(cur));
        }
    }

    int query(int x) {
        auto l = s.lower_bound(x);
        return l->a * x + l->b;
    }
};
