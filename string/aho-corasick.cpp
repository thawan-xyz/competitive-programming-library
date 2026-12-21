// Aho-Corasick: every occurrence of many patterns in a text
// insert(s): adds s, returns its end node | O(len(s)) | S(len(s))
// build(): fail and exit links, order = nodes in bfs order | O(26 n)
// match(s): {start, end node} of every match in s | O(len(s) + matches)
// Warn: strings in a..z | call build after the inserts
struct aho_corasick {
    struct node {
        int len = 0, end = 0;
        int fail = 0, exit = 0;
        array<int, 26> next = {};
    };

    vector<node> t = {node()};
    vector<int> order;

    int insert(const string &s) {
        int a = 0;
        for (char h : s) {
            int c = h - 'a';
            if (t[a].next[c] == 0) {
                t[a].next[c] = t.size(), t.emplace_back();
            }
            a = t[a].next[c];
        }
        t[a].end++;
        return a;
    }

    void build() {
        order = {0};
        for (int i = 0; i < order.size(); ++i) {
            int a = order[i], f = t[a].fail;
            t[a].exit = (t[f].end > 0) ? f : t[f].exit;
            for (int c = 0; c < 26; ++c) {
                int b = t[a].next[c];
                if (b == 0) {
                    t[a].next[c] = t[f].next[c];
                } else {
                    t[b].fail = (a == 0) ? 0 : t[f].next[c];
                    t[b].len = t[a].len + 1, order.push_back(b);
                }
            }
        }
    }

    vector<array<int, 2>> match(const string &s) {
        vector<array<int, 2>> p;
        for (int i = 0, a = 0; i < s.size(); ++i) {
            a = t[a].next[s[i] - 'a'];
            for (int b = a; b != 0; b = t[b].exit) {
                if (t[b].end > 0) p.push_back({i - t[b].len + 1, b});
            }
        }
        return p;
    }
};
