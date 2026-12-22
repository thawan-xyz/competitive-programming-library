// Circle: center o and radius r
// contains(c, p): p is inside c or on its border
// inter(c, x): T float | points of c on x, {} if concentric circles
// inter_area(c, d): T float | area of the intersection of the disks c, d
// tangents(c, p): T float | points of c touched by the tangents from p
// tangents(c, d): T float | common tangents as {point on c, point on d}
// Note: every function is O(1)
template <typename T> struct circle {
    point<T> o;
    T r;

    friend bool contains(circle c, point<T> p) {
        return sign(dist2(c.o, p) - c.r * c.r) <= 0;
    }

    friend vector<point<T>> inter(circle c, line<T> l) {
        auto [o, r] = c;
        T h2 = r * r - l.side(o) * l.side(o) / norm(l.v);
        if (sign(h2) < 0) return {};
        point<T> p = l.proj(o);
        if (sign(h2) == 0) return {p};
        point<T> h = l.v * T(sqrt(h2 / norm(l.v)));
        return {p - h, p + h};
    }

    friend vector<point<T>> inter(circle c, segment<T> s) {
        auto [a, b] = s;
        if (a == b) {
            if (sign(dist2(a, c.o) - c.r * c.r) == 0) return {a};
            return {};
        }
        vector<point<T>> res;
        for (auto p : inter(c, line(a, b))) {
            if (contains(s, p)) res.push_back(p);
        }
        return res;
    }

    friend vector<point<T>> inter(circle c, circle d) {
        auto [o1, r1] = c;
        auto [o2, r2] = d;
        point<T> v = o2 - o1;
        T d2 = norm(v);
        if (sign(d2) == 0) return {};
        T op = (d2 + r1 * r1 - r2 * r2) / 2, h2 = r1 * r1 - op * op / d2;
        if (sign(h2) < 0) return {};
        point<T> p = o1 + v * (op / d2);
        if (sign(h2) == 0) return {p};
        point<T> h = perp(v) * T(sqrt(h2 / d2));
        return {p - h, p + h};
    }

    friend T inter_area(circle c, circle d) {
        auto [o1, r1] = c;
        auto [o2, r2] = d;
        T e = abs(o2 - o1), pi = acos(T(-1));
        if (sign(e - r1 - r2) >= 0) return 0;
        T m = min(r1, r2);
        if (sign(e - abs(r1 - r2)) <= 0) return pi * m * m;
        auto angle = [&](T x, T y) {
            T cos = (e * e + x * x - y * y) / (2 * e * x);
            return 2 * acos(clamp(cos, T(-1), T(1)));
        };
        T h1 = angle(r1, r2), h2 = angle(r2, r1);
        return (r1 * r1 * (h1 - sin(h1)) + r2 * r2 * (h2 - sin(h2))) / 2;
    }

    friend vector<point<T>> tangents(circle c, point<T> p) {
        auto [o, r] = c;
        point<T> v = p - o;
        T d2 = norm(v), h2 = d2 - r * r;
        if (sign(h2) < 0) return {};
        point<T> q = o + v * (r * r / d2);
        if (sign(h2) == 0) return {q};
        point<T> h = perp(v) * T(r * sqrt(h2) / d2);
        return {q - h, q + h};
    }

    friend vector<pair<point<T>, point<T>>> tangents(circle c, circle d) {
        auto [o1, r1] = c;
        auto [o2, r2] = d;
        point<T> v = o2 - o1;
        T d2 = norm(v);
        if (sign(d2) == 0) return {};
        vector<pair<point<T>, point<T>>> res;
        for (T s : {T(1), T(-1)}) {
            T dr = r1 - s * r2, h2 = d2 - dr * dr;
            if (sign(h2) < 0) continue;
            for (T t : {T(-1), T(1)}) {
                T h = t * sqrt(max(h2, T(0)));
                point<T> w = (v * dr + perp(v) * h) / d2;
                res.push_back({o1 + w * r1, o2 + w * (s * r2)});
                if (sign(h2) == 0) break;
            }
        }
        return res;
    }
};

// incircle(a, b, c): T float | circle inside abc, {} if flat O(1)
template <typename T> circle<T> incircle(point<T> a, point<T> b, point<T> c) {
    T ab = abs(b - a), bc = abs(c - b), ac = abs(c - a), p = ab + bc + ac;
    if (sign(p) == 0) return {};
    point<T> o = (a * bc + b * ac + c * ab) / p;
    return {o, 2 * area(a, b, c) / p};
}

// circumcircle(a, b, c): T float | circle through abc, {} if collinear O(1)
template <typename T> circle<T> circumcircle(point<T> a, point<T> b, point<T> c) {
    point<T> v = b - a, w = c - a;
    T h = cross(v, w);
    if (sign(h) == 0) return {};
    point<T> o = a + perp(v * norm(w) - w * norm(v)) / (2 * h);
    return {o, abs(o - a)};
}

// min_enclosing_circle(p): T float | smallest circle containing p, expected O(n)
template <typename T> circle<T> min_enclosing_circle(vector<point<T>> p) {
    auto now = chrono::steady_clock::now().time_since_epoch();
    shuffle(p.begin(), p.end(), mt19937(now.count()));
    circle<T> c = {p[0], 0};
    for (int i = 0; i < p.size(); ++i) {
        if (contains(c, p[i])) continue;
        c = {p[i], 0};
        for (int j = 0; j < i; ++j) {
            if (contains(c, p[j])) continue;
            point<T> o = (p[i] + p[j]) / T(2);
            c = {o, abs(o - p[i])};
            for (int k = 0; k < j; ++k) {
                if (not contains(c, p[k])) c = circumcircle(p[i], p[j], p[k]);
            }
        }
    }
    return c;
}
