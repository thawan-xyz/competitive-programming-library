// Segment: from a to b
// contains(s, p): p is on s
// proper(s, t): s and t cross at one point inside both
// intersects(s, t): s and t share a point
// inter(a, b): T float | points of a and b, both ends if they overlap
// dist(a, b): distance between a and b
// Note: every function is O(1)
template <typename T> struct segment {
    point<T> a, b;

    friend bool contains(segment s, point<T> p) {
        auto [a, b] = s;
        return sign(orient(a, b, p)) == 0 and sign(dot(a - p, b - p)) <= 0;
    }

    friend bool proper(segment s, segment t) {
        auto [a, b] = s;
        auto [c, d] = t;
        int ab = sign(orient(c, d, a)) * sign(orient(c, d, b));
        int cd = sign(orient(a, b, c)) * sign(orient(a, b, d));
        return ab < 0 and cd < 0;
    }

    friend bool intersects(segment s, segment t) {
        if (proper(s, t)) return true;
        bool ends = contains(t, s.a) or contains(t, s.b);
        return ends or contains(s, t.a) or contains(s, t.b);
    }

    friend vector<point<T>> inter(segment s, segment t) {
        auto [a, b] = s;
        auto [c, d] = t;
        if (proper(s, t)) {
            T oa = orient(c, d, a), ob = orient(c, d, b);
            return {(a * ob - b * oa) / (ob - oa)};
        }
        vector<point<T>> p;
        for (auto q : {a, b}) if (contains(t, q)) p.push_back(q);
        for (auto q : {c, d}) if (contains(s, q)) p.push_back(q);
        sort(p.begin(), p.end());
        p.erase(unique(p.begin(), p.end()), p.end());
        return p;
    }

    friend vector<point<T>> inter(line<T> l, segment s) {
        auto [a, b] = s;
        T sa = l.side(a), sb = l.side(b);
        if (sign(sa) * sign(sb) > 0) return {};
        if (sign(sa) == 0 and sign(sb) == 0) {
            if (b < a) swap(a, b);
            if (a == b) return {a};
            return {a, b};
        }
        return {(a * sb - b * sa) / (sb - sa)};
    }

    friend float dist(segment s, point<T> p) {
        auto [a, b] = s;
        bool inside = dot(b - a, p - a) > 0 and dot(a - b, p - b) > 0;
        if (a != b and inside) return dist(line(a, b), p);
        return min(abs(p - a), abs(p - b));
    }

    friend float dist(line<T> l, segment s) {
        auto [a, b] = s;
        if (sign(l.side(a)) * sign(l.side(b)) <= 0) return 0;
        return min(dist(l, a), dist(l, b));
    }

    friend float dist(segment s, segment t) {
        if (proper(s, t)) return 0;
        return min({dist(s, t.a), dist(s, t.b), dist(t, s.a), dist(t, s.b)});
    }

    friend float dist(segment s, ray<T> r) {
        auto [a, b] = s;
        auto [c, d] = r;
        if (c == d) return dist(s, c);
        point<T> v = d - c, w = b - a;
        int k = sign(cross(v, w));
        if (k != 0) {
            int s1 = sign(cross(a - c, w)) * k;
            int s2 = sign(cross(a - c, v)) * k;
            int s3 = sign(cross(a - c, v) - cross(v, w)) * k;
            if (s1 >= 0 and s2 >= 0 and s3 <= 0) return 0;
        }
        return min({dist(r, a), dist(r, b), dist(s, c)});
    }
};
