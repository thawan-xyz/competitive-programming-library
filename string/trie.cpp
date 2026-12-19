// Trie: multiset of strings with prefix counts
// Warn: strings in a..z
struct trie {
    struct node {
        int pref = 0, end = 0;
        array<int, 26> child = {};
    };

    vector<node> tree = {node()};

    // node of the prefix s, or -1 | O(len(s))
    int find(const string &s) {
        int a = 0;
        for (char h : s) {
            int c = h - 'a';
            a = tree[a].child[c];
            if (a == 0) return -1;
        }
        return a;
    }

    // d more copies of s, d < 0 removes | O(len(s)) | S(len(s))
    void update(const string &s, int d) {
        int a = 0;
        tree[a].pref += d;
        for (char h : s) {
            int c = h - 'a';
            if (tree[a].child[c] == 0) {
                tree[a].child[c] = tree.size();
                tree.emplace_back();
            }
            a = tree[a].child[c];
            tree[a].pref += d;
        }
        tree[a].end += d;
    }
};
