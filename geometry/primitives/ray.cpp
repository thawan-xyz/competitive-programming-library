// from a through b
template <typename T> struct ray {
    point<T> a, b;

    // p is on r | O(1)
    friend bool contains(ray r, point<T> p) {
        auto [a, b] = r;
        if (a == b) return p == a;
        return sign(orient(a, b, p)) == 0 and sign(dot(b - a, p - a)) >= 0;
    }

    // distance from p to r | O(1)
    friend float dist(ray r, point<T> p) {
        auto [a, b] = r;
        if (a != b and dot(b - a, p - a) > 0) return dist(line(a, b), p);
        return abs(p - a);
    }

    // distance between l and r | O(1)
    friend float dist(line<T> l, ray r) {
        auto [a, b] = r;
        int sa = sign(l.side(a)), sv = sign(cross(l.v, b - a));
        if (sa == 0 or sa * sv < 0) return 0;
        return dist(l, a);
    }

    // distance between r and q | O(1)
    friend float dist(ray r, ray q) {
        auto [a, b] = r;
        auto [c, d] = q;
        if (a == b) return dist(q, a);
        if (c == d) return dist(r, c);
        point<T> v = b - a, w = d - c;
        int k = sign(cross(v, w));
        if (k != 0) {
            int sv = sign(cross(c - a, v)) * k;
            int sw = sign(cross(c - a, w)) * k;
            if (sv >= 0 and sw >= 0) return 0;
        }
        return min(dist(r, c), dist(q, a));
    }
};
