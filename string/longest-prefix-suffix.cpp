// Longest Prefix Suffix: lps[i] is the longest proper prefix of s[0..i] that is also a suffix of it
// Time: O(N) | Space: O(N)
// Note: to find p in t, run it on p + '#' + t, each lps[i] == p.length() is an occurrence ending at i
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
