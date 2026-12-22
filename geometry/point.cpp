// Point: 2D point and vector with T coordinates, int or float
// sign(v): -1, 0 or 1, with eps = 1e-9 if T is float
template <typename T> int sign(T v) {
    if constexpr (is_floating_point_v<T>) return (v > 1e-9) - (v < -1e-9);
    else return (v > 0) - (v < 0);
}

// cross(p, q): > 0 if q is to the left of p
// norm(p): abs(p)^2
// orient(a, b, c): > 0 if c is to the left of a -> b
// perp(p): p rotated by 90 degrees counter-clockwise
// rotate(p, a): T float | p rotated by a radians counter-clockwise
// angle(v, w): angle from v to w in [-pi, pi], > 0 if counter-clockwise
// closest_pair(p): n >= 2 | {min dist2, i, j} O(n log n)
// Note: every function is O(1), except closest_pair
template <typename T> struct point {
    T x = 0, y = 0;

    point() {}
    point(T x, T y): x(x), y(y) {}
    point operator+(point o) const { return {x + o.x, y + o.y}; }
    point operator-(point o) const { return {x - o.x, y - o.y}; }
    point operator-() const { return {-x, -y}; }
    point operator*(T k) const { return {x * k, y * k}; }
    point operator/(T k) const { return {x / k, y / k}; }
    bool operator<(point o) const { return pair(x, y) < pair(o.x, o.y); }

    bool operator==(point o) const {
        return sign(x - o.x) == 0 and sign(y - o.y) == 0;
    }

    friend istream &operator>>(istream &is, point &p) {
        return is >> p.x >> p.y;
    }

    friend T dot(point p, point q) { return p.x * q.x + p.y * q.y; }
    friend T cross(point p, point q) { return p.x * q.y - p.y * q.x; }
    friend T norm(point p) { return dot(p, p); }
    friend float abs(point p) { return sqrt(norm(p)); }
    friend T dist2(point a, point b) { return norm(a - b); }

    friend T orient(point a, point b, point c) {
        return cross(b - a, c - a);
    }

    friend point perp(point p) { return {-p.y, p.x}; }

    friend point rotate(point p, T a) {
        return {p.x * cos(a) - p.y * sin(a), p.x * sin(a) + p.y * cos(a)};
    }

    friend float angle(point v, point w) {
        return atan2(cross(v, w), dot(v, w));
    }

    friend tuple<T, int, int> closest_pair(const vector<point> &p) {
        int n = p.size();
        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        sort(id.begin(), id.end(), [&](int i, int j) { return p[i] < p[j]; });
        T best = dist2(p[0], p[1]);
        int i = 0, j = 1;
        set<pair<T, int>> active;
        for (int r = 0, l = 0; r < n; ++r) {
            point q = p[id[r]];
            while (l < r) {
                point o = p[id[l]];
                if ((q.x - o.x) * (q.x - o.x) < best) break;
                active.erase({o.y, id[l++]});
            }
            T d = sqrtl(best) + 1;
            auto it = active.lower_bound({q.y - d, -1});
            while (it != active.end() and it->first <= q.y + d) {
                T c = dist2(q, p[it->second]);
                if (c < best) best = c, i = it->second, j = id[r];
                it++;
            }
            active.insert({q.y, id[r]});
        }
        return {best, i, j};
    }
};

// polar_sort(p, o, v): by angle to v in (-pi, pi] around o, then distance O(n log n)
template <typename T>
void polar_sort(vector<point<T>> &p, point<T> o = {}, point<T> v = {1, 0}) {
    auto upper = [&](point<T> a) {
        int c = sign(cross(v, a));
        return c > 0 or (c == 0 and sign(dot(v, a)) < 0);
    };
    sort(p.begin(), p.end(), [&](point<T> a, point<T> b) {
        a = a - o, b = b - o;
        if (upper(a) != upper(b)) return upper(a) < upper(b);
        int c = sign(cross(a, b));
        if (c != 0) return c > 0;
        return norm(a) < norm(b);
    });
}
