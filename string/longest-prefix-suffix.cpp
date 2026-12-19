// Longest Prefix Suffix: lps[i] = longest border of s[0..i] | O(n)
// Warn: p in t ends at i if lps[i] = len(p) on p + '#' + t
vector<int> longest_prefix_suffix(string &s) {
    int n = s.length();
    vector<int> lps(n);
    for (int i = 1; i < n; ++i) {
        int j = lps[i - 1];
        while (j != 0 and s[i] != s[j]) j = lps[j - 1];
        if (s[i] == s[j]) j++;
        lps[i] = j;
    }
    return lps;
}
