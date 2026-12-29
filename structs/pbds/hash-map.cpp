// Hash Map: gp_hash_table safe against anti-hash tests
// m[k], m.find(k) and m.erase(k), expected O(1)
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;

struct safe_hash {
    size_t operator()(size_t x) const {
        static size_t r = chrono::steady_clock::now().time_since_epoch().count();
        x = ((x + r) ^ (x + r) >> 30) * 0xbf58476d1ce4e5b9;
        x = (x ^ x >> 27) * 0x94d049bb133111eb;
        return x ^ x >> 31;
    }

    size_t operator()(const auto &v) const requires requires { v.begin(); } {
        return accumulate(v.begin(), v.end(), size_t(0), [&](size_t h, size_t x) { return (*this)(h + x); });
    }
};

template <typename K, typename V> using hash_map = gp_hash_table<K, V, safe_hash>;
