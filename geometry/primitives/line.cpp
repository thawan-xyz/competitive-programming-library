// Line: cross(v, p) = c, the points p on the line with direction v
// line(v, c): cross(v, p) = c
// line(a, b, c): a x + b y = c
// line(p, q): through p and q
// side(p): > 0 if p is to the left of the line, 0 if on it
// comp(p, q): p comes before q along v
// perp_through(p): perpendicular line through p
// parallel_through(p): parallel line through p
// shift(t): T float | line moved by t to its left
// proj(p): T float | projection of p on the line
// refl(p): T float | reflection of p over the line
// dist(a, b): distance between a and b
// inter(l, r): T float | point of l and r, {} if parallel
// Note: every function is O(1)
template <typename T> struct line {
    point<T> v;
    T c;

    line(point<T> v, T c): v(v), c(c) {}
    line(T a, T b, T c): v(b, -a), c(c) {}
    line(point<T> p, point<T> q): v(q - p), c(cross(v, p)) {}
    T side(point<T> p) { return cross(v, p) - c; }
    bool comp(point<T> p, point<T> q) { return dot(v, p) < dot(v, q); }
    line perp_through(point<T> p) { return line(p, p + perp(v)); }
    line parallel_through(point<T> p) { return line(v, cross(v, p)); }
    line shift(T t) { return line(v, c + t * abs(v)); }
    point<T> proj(point<T> p) { return p - perp(v) * side(p) / norm(v); }

    point<T> refl(point<T> p) {
        return p - perp(v) * (2 * side(p)) / norm(v);
    }

    friend float dist(line l, point<T> p) {
        return abs(l.side(p)) / abs(l.v);
    }

    friend float dist(line l, line r) {
        if (sign(cross(l.v, r.v)) != 0) return 0;
        float k = (float) dot(l.v, r.v) / norm(l.v);
        return abs(r.c / k - l.c) / abs(l.v);
    }

    friend vector<point<T>> inter(line l, line r) {
        T d = cross(l.v, r.v);
        if (sign(d) == 0) return {};
        return {(r.v * l.c - l.v * r.c) / d};
    }
};
