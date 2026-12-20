template <typename T> struct line {
    point<T> v;
    T c;

    // cross(v, p) = c
    line(point<T> v, T c): v(v), c(c) {}

    // a x + b y = c
    line(T a, T b, T c): v(b, -a), c(c) {}

    // through p and q
    line(point<T> p, point<T> q): v(q - p), c(cross(v, p)) {}

    // > 0 if p is to the left of the line, 0 if on it | O(1)
    T side(point<T> p) { return cross(v, p) - c; }

    // p comes before q along v | O(1)
    bool comp(point<T> p, point<T> q) { return dot(v, p) < dot(v, q); }

    // perpendicular line through p | O(1)
    line perp_through(point<T> p) { return line(p, p + perp(v)); }

    // parallel line through p | O(1)
    line parallel_through(point<T> p) { return line(v, cross(v, p)); }

    // T float | line moved by t to its left | O(1)
    line shift(T t) { return line(v, c + t * abs(v)); }

    // T float | projection of p on the line | O(1)
    point<T> proj(point<T> p) { return p - perp(v) * side(p) / norm(v); }

    // T float | reflection of p over the line | O(1)
    point<T> refl(point<T> p) {
        return p - perp(v) * (2 * side(p)) / norm(v);
    }

    // distance from p to l | O(1)
    friend float dist(line l, point<T> p) {
        return abs(l.side(p)) / abs(l.v);
    }

    // distance between l and r, 0 if they cross | O(1)
    friend float dist(line l, line r) {
        if (sign(cross(l.v, r.v)) != 0) return 0;
        float k = (float) dot(l.v, r.v) / norm(l.v);
        return abs(r.c / k - l.c) / abs(l.v);
    }

    // T float | point of l and r, {} if parallel | O(1)
    friend vector<point<T>> inter(line l, line r) {
        T d = cross(l.v, r.v);
        if (sign(d) == 0) return {};
        return {(r.v * l.c - l.v * r.c) / d};
    }
};
