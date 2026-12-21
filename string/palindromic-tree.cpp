// Palindromic Tree: one node for each distinct palindrome of s
// extend(h): s += h, last = longest palindromic suffix | O(1) amortized
// Note: link = longest proper palindromic suffix | size(tree) - 2 nodes
// Warn: strings in a..z | 0 is the root of len 0, 1 the root of len -1
struct palindromic_tree {
    struct node {
        int len, link = 0;
        array<int, 26> next = {};
    };

    int last = 0;
    string s = "$";
    vector<node> tree = {{0, 1}, {-1, 0}};

    int follow(int i) {
        while (s[s.size() - tree[i].len - 2] != s.back()) i = tree[i].link;
        return i;
    }

    void extend(char h) {
        int c = h - 'a';
        s += h;
        last = follow(last);
        if (tree[last].next[c] == 0) {
            int link = tree[follow(tree[last].link)].next[c];
            tree.push_back({tree[last].len + 2, link});
            tree[last].next[c] = tree.size() - 1;
        }
        last = tree[last].next[c];
    }
};
