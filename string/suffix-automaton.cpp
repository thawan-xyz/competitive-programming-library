// Suffix Automaton: smallest automaton that reads every substring of s
// extend(h): s += h | O(26) amortized
// find(t): state of t, or 0 if t is not a substring | O(size(t))
// count(): once, after the extends | fills cnt | O(n log n)
// distinct(): number of distinct nonempty substrings | O(n)
// Note: a state groups the substrings with the same set of end positions
// Warn: strings in a..z | root = 1, state 0 is null
struct suffix_automaton {
    // pos = end of the first occurrence | cnt = occurrences, after count
    struct node {
        int len = 0, pos = -1;
        int link = 0, cnt = 0;
        array<int, 26> next = {};
    };

    int last = 1;
    vector<node> tree = {node(), node()};

    void extend(char h) {
        int c = h - 'a', cur = tree.size(), i = last;
        tree.push_back({tree[last].len + 1, tree[last].len, 1, 1});
        last = cur;
        while (i != 0 and tree[i].next[c] == 0) {
            tree[i].next[c] = cur;
            i = tree[i].link;
        }
        if (i == 0) return;
        int j = tree[i].next[c];
        if (tree[i].len + 1 == tree[j].len) {
            tree[cur].link = j;
            return;
        }
        int clone = tree.size();
        tree.push_back(tree[j]);
        tree[clone].len = tree[i].len + 1;
        tree[clone].cnt = 0;
        while (i != 0 and tree[i].next[c] == j) {
            tree[i].next[c] = clone;
            i = tree[i].link;
        }
        tree[cur].link = tree[j].link = clone;
    }

    int find(const string &t) {
        int i = 1;
        for (char h : t) i = tree[i].next[h - 'a'];
        return i;
    }

    void count() {
        vector<int> order(tree.size() - 2);
        iota(order.begin(), order.end(), 2);
        sort(order.begin(), order.end(), [&](int i, int j) {
            return tree[i].len > tree[j].len;
        });
        for (int i : order) tree[tree[i].link].cnt += tree[i].cnt;
    }

    int distinct() {
        int ans = 0;
        for (int i = 2; i < tree.size(); ++i) {
            ans += tree[i].len - tree[tree[i].link].len;
        }
        return ans;
    }
};
