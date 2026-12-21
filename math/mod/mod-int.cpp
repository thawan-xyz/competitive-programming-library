// Modular Integer: integer modulo mod
// a / b: mod prime | a * b^(-1) | O(log mod)
// inv(): mod prime | a^(-1) | O(log mod)
// pow(e): a^e | O(log e)
// Warn: mod >= 2^31 needs (int128) v * o.v % mod in *
template <int mod> struct mod_int {
    int v;

    mod_int(int x = 0): v(x % mod) {
        if (v < 0) v += mod;
    }

    mod_int operator+(mod_int o) const {
        if ((o.v += v) >= mod) o.v -= mod;
        return o;
    }

    mod_int operator-(mod_int o) const {
        if ((o.v = v - o.v) < 0) o.v += mod;
        return o;
    }

    mod_int operator*(mod_int o) const { return v * o.v % mod; }
    mod_int operator/(mod_int o) const { return *this * o.inv(); }
    mod_int inv() const { return pow(mod - 2); }

    mod_int pow(int e) const {
        mod_int r = 1, a = *this;
        while (e > 0) {
            if (e & 1) r = r * a;
            a = a * a, e >>= 1;
        }
        return r;
    }
};
