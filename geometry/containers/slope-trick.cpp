// Slope Trick: convex piecewise linear f, kept by its breakpoints
struct slope_trick {
    static constexpr int inf = 1e18;
    int min_f = 0, add_l = 0, add_r = 0;
    priority_queue<int> l, r;

    int top_l() { return l.empty() ? -inf : l.top() + add_l; }
    int top_r() { return r.empty() ? inf : -r.top() + add_r; }
    void push_l(int a) { l.push(a - add_l); }
    void push_r(int a) { r.push(add_r - a); }

    // f(x) += max(0, x - a) | O(log n)
    void add_right(int a) {
        min_f += max<int>(0, top_l() - a);
        push_l(a), push_r(top_l()), l.pop();
    }

    // f(x) += max(0, a - x) | O(log n)
    void add_left(int a) {
        min_f += max<int>(0, a - top_r());
        push_r(a), push_l(top_r()), r.pop();
    }

    // f(x) += abs(x - a) | O(log n)
    void add_abs(int a) { add_right(a), add_left(a); }

    // f(x) = min of f(y) for y <= x | O(1)
    void prefix_min() { r = {}; }

    // f(x) = min of f(y) for y >= x | O(1)
    void suffix_min() { l = {}; }

    // a <= b | f(x) = min of f(y) for x - b <= y <= x - a | O(1)
    void shift(int a, int b) { add_l += a, add_r += b; }

    // f(x) | O(n log n)
    int get(int x) {
        int y = min_f;
        for (auto h = l; h.size(); h.pop()) {
            y += max<int>(0, h.top() + add_l - x);
        }
        for (auto h = r; h.size(); h.pop()) {
            y += max<int>(0, x - add_r + h.top());
        }
        return y;
    }
};
