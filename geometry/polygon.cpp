// Polygon: p as a vector of points in order, area, hull and point location

// area(a, b, c): area of the triangle abc O(1)
template <typename T> float area(point<T> a, point<T> b, point<T> c) {
    return abs(orient(a, b, c)) / 2.0;
}

// area(p): area of p O(n)
template <typename T> float area(const vector<point<T>> &p) {
    T a = 0;
    for (int i = 0, n = p.size(); i < n; ++i) {
        a += cross(p[i], p[(i + 1) % n]);
    }
    return abs(a) / 2.0;
}

// picks_theorem(i, b): area of a lattice polygon, i inside, b on the border O(1)
float picks_theorem(int i, int b) { return i + b / 2.0 - 1; }

// boundary_points(p): integer vertices | integer points on the border of p O(n log c)
template <typename T> int boundary_points(const vector<point<T>> &p) {
    int c = 0;
    for (int i = 0, n = p.size(); i < n; ++i) {
        point<T> d = p[(i + 1) % n] - p[i];
        c += gcd((long long) d.x, (long long) d.y);
    }
    return c;
}

// winding_number(p, a): turns of p around a, 0 if a is out or on the border O(n)
template <typename T> int winding_number(const vector<point<T>> &p, point<T> a) {
    int w = 0;
    for (int i = 0, n = p.size(); i < n; ++i) {
        point<T> s = p[i], t = p[(i + 1) % n];
        if (contains(segment<T>{s, t}, a)) return 0;
        int d = (t.y >= a.y) - (s.y >= a.y);
        if (d * sign(orient(s, t, a)) > 0) w += d;
    }
    return w;
}

// convex_hull(p, col): counter-clockwise hull, col keeps collinear points O(n log n)
template <typename T> vector<point<T>> convex_hull(vector<point<T>> p, bool col) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size(), lim = not col;
    if (n < 3) return p;
    bool all = col;
    for (int i = 2; i < n; ++i) all &= sign(orient(p[0], p[1], p[i])) == 0;
    if (all) return p;
    vector<point<T>> h;
    for (int k = 0; k < 2; ++k) {
        int s = h.size();
        for (point<T> q : p) {
            while (h.size() >= s + 2) {
                if (sign(orient(h[h.size() - 2], h.back(), q)) >= lim) break;
                h.pop_back();
            }
            h.push_back(q);
        }
        h.pop_back();
        reverse(p.begin(), p.end());
    }
    return h;
}

// in_convex(p, a): p from convex_hull(p, false) | 1 in, 0 border, -1 out O(log n)
template <typename T> int in_convex(const vector<point<T>> &p, point<T> a) {
    int n = p.size();
    if (n < 3) return contains(segment<T>{p[0], p.back()}, a) ? 0 : -1;
    if (sign(orient(p[0], p[1], a)) < 0) return -1;
    if (sign(orient(p[0], p[n - 1], a)) > 0) return -1;
    int l = 1, r = n - 1;
    while (r - l > 1) {
        int m = (l + r) / 2;
        if (sign(orient(p[0], p[m], a)) >= 0) l = m;
        else r = m;
    }
    int s = sign(orient(p[l], p[l + 1], a));
    if (s < 0) return -1;
    if (s == 0) return 0;
    if (l == 1 and sign(orient(p[0], p[1], a)) == 0) return 0;
    if (l == n - 2 and sign(orient(p[0], p[n - 1], a)) == 0) return 0;
    return 1;
}

// farthest_pair(p): max dist2 between two points of p O(n log n)
template <typename T> T farthest_pair(const vector<point<T>> &p) {
    vector<point<T>> h = convex_hull(p, false);
    int n = h.size();
    if (n < 3) return dist2(h[0], h.back());
    auto edge = [&](int k) { return h[(k + 1) % n] - h[k]; };
    T best = 0;
    for (int i = 0, j = 1; i < n; ++i) {
        while (sign(cross(edge(i), edge(j))) > 0) j = (j + 1) % n;
        best = max({best, dist2(h[i], h[j]), dist2(h[(i + 1) % n], h[j])});
    }
    return best;
}

// polygon_cut(p, l): T float, p convex | part of p with l.side(x) >= 0 O(n)
template <typename T> vector<point<T>> polygon_cut(const vector<point<T>> &p, line<T> l) {
    vector<point<T>> res;
    for (int i = 0, n = p.size(); i < n; ++i) {
        point<T> a = p[i], b = p[(i + 1) % n];
        int sa = sign(l.side(a)), sb = sign(l.side(b));
        if (sa >= 0) res.push_back(a);
        if (sa * sb < 0) res.push_back(inter(l, segment<T>{a, b})[0]);
    }
    return res;
}

// minkowski(p, q): p, q without col in convex_hull | a + b, a in p, b in q O(n + m)
template <typename T> vector<point<T>> minkowski(vector<point<T>> p, vector<point<T>> q) {
    auto start = [](vector<point<T>> &v) {
        rotate(v.begin(), min_element(v.begin(), v.end()), v.end());
        v.push_back(v[0]), v.push_back(v[1]);
    };
    start(p), start(q);
    vector<point<T>> res;
    int i = 0, j = 0;
    while (i < p.size() - 2 or j < q.size() - 2) {
        res.push_back(p[i] + q[j]);
        int c = sign(cross(p[i + 1] - p[i], q[j + 1] - q[j]));
        if (c >= 0 and i < p.size() - 2) i++;
        if (c <= 0 and j < q.size() - 2) j++;
    }
    return res;
}
