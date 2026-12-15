// KMP Automaton: aut[i][c] is the matched length of s after reading c with i chars matched
// Time: O(26 N) | Space: O(26 N)
// Note: aut[n] continues after a full match, so it counts the occurrences of s in t
vector<array<int, 26>> kmp_automaton(const string &s) {
    int n = s.size();
    vector<array<int, 26>> aut(n + 1);
    if (n > 0) aut[0][s[0] - 'a'] = 1;
    for (int i = 1, j = 0; i <= n; ++i) {
        aut[i] = aut[j];
        if (i < n) {
            aut[i][s[i] - 'a'] = i + 1;
            j = aut[j][s[i] - 'a'];
        }
    }
    return aut;
}
