// Ternary Search: x in [l, r] with max fun(x) if is max, else min fun(x)
// Note: fun is unimodal on [l, r]

// ternary_search(l, r, is_max): int x O(log(r - l))
int ternary_search(int l, int r, bool is_max) {
    int a = l, b = r;
    while (l < r) {
        int m = l + (r - l) / 2;
        bool up = fun(m) < fun(m + 1);
        if (up == is_max) l = m + 1;
        else r = m;
    }
    for (int x : {a, b}) {
        bool up = fun(l) < fun(x);
        if (up == is_max) l = x;
    }
    return l;
}

// ternary_search(l, r, is_max): float x O(100)
float ternary_search(float l, float r, bool is_max) {
    for (int i = 0; i < 100; ++i) {
        float m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
        bool up = fun(m1) < fun(m2);
        if (up == is_max) l = m1;
        else r = m2;
    }
    return (l + r) / 2;
}
