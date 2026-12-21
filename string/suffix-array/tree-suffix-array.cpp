// Tree Suffix Array: nodes sorted by s[a], s[p(a)], ..., s[root]
// tree_suffix_array(s, g): s[a] = letter of a | O(n log n) | S(n log n)
// longest_common_prefix(a, b): lcp of the strings of a and b | O(log n)
// search(t): [l, r) of i where t is a prefix of suf[i] | O(m log n)
// less_equal(t): number of a with the string of a <= t | O(m log n)
// Note: root = 0, m = size(t) | lcp[i] = lcp of suf[i - 1] and suf[i]
struct tree_suffix_array {
    int n, log;
    string s;
    vector<int> suf, depth, lcp;
    vector<vector<int>> up, rank;

    tree_suffix_array(const string &s, const vector<vector<int>> &g): n(s.size()), s(s) {
        suf.resize(n + 1), depth.resize(n + 1), lcp.resize(n);
        vector<int> p(n + 1, n), q = {0};
        depth[0] = 1;
        for (int i = 0; i < q.size(); ++i) {
            int a = q[i];
            for (int b : g[a]) {
                if (b == p[a]) continue;
                p[b] = a, depth[b] = depth[a] + 1;
                q.push_back(b);
            }
        }
        vector<int> temp(n + 1), cnt(max<int>(256, n + 1));
        auto radix = [&](const vector<int> &key) {
            fill(cnt.begin(), cnt.end(), 0);
            for (int i = 0; i <= n; ++i) cnt[key[i]]++;
            for (int i = 1; i < cnt.size(); ++i) cnt[i] += cnt[i - 1];
            for (int i = n; i >= 0; --i) temp[--cnt[key[suf[i]]]] = suf[i];
            swap(suf, temp);
        };
        up = {p};
        rank = {vector<int>(n + 1)};
        for (int i = 0; i < n; ++i) rank[0][i] = s[i];
        iota(suf.begin(), suf.end(), 0);
        for (int k = 0; true; ++k) {
            vector<int> key(n + 1), next(n + 1), jump(n + 1);
            for (int i = 0; i <= n; ++i) key[i] = rank[k][up[k][i]];
            radix(key);
            radix(rank[k]);
            for (int i = 1; i <= n; ++i) {
                int a = suf[i - 1], b = suf[i];
                next[b] = next[a] + (rank[k][a] != rank[k][b] or key[a] != key[b]);
            }
            rank.push_back(next);
            if (k > 0 and next[suf[n]] == rank[k][suf[n]]) break;
            for (int i = 0; i <= n; ++i) jump[i] = up[k][up[k][i]];
            up.push_back(jump);
        }
        log = up.size();
        suf.erase(suf.begin());
        for (int i = 1; i < n; ++i) {
            lcp[i] = longest_common_prefix(suf[i - 1], suf[i]);
        }
    }

    int longest_common_prefix(int a, int b) {
        if (rank[log][a] == rank[log][b]) return depth[a];
        int h = 0;
        for (int k = log - 1; k >= 0; --k) {
            if (rank[k][a] != rank[k][b]) continue;
            h += 1 << k;
            a = up[k][a], b = up[k][b];
        }
        return h;
    }

    array<int, 2> search(const string &t) {
        auto cmp = [&](int a) {
            for (char c : t) {
                if (a == n or s[a] < c) return -1;
                if (s[a] > c) return 1;
                a = up[0][a];
            }
            return 0;
        };
        auto it = suf.begin();
        auto less = [&](int a) { return cmp(a) < 0; };
        auto equal = [&](int a) { return cmp(a) == 0; };
        int l = partition_point(it, suf.end(), less) - it;
        int r = partition_point(it + l, suf.end(), equal) - it;
        return {l, r};
    }

    int less_equal(const string &t) {
        auto cmp = [&](int a) {
            for (char c : t) {
                if (a == n or s[a] < c) return true;
                if (s[a] > c) return false;
                a = up[0][a];
            }
            return a == n;
        };
        return partition_point(suf.begin(), suf.end(), cmp) - suf.begin();
    }
};
