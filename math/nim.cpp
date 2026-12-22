// Nim: grundy numbers and winners of nim games

// grundy(n, moves): g[i] = grundy of a pile with i stones O(n size(moves))
vector<int> grundy(int n, const vector<int> &moves) {
    vector<int> g(n + 1), seen(moves.size() + 1, -1);
    for (int i = 1; i <= n; ++i) {
        for (int m : moves) if (m <= i) seen[g[i - m]] = i;
        while (seen[g[i]] == i) g[i]++;
    }
    return g;
}

// nim(piles, moves): first player wins with these piles and moves O(max size(moves))
bool nim(const vector<int> &piles, const vector<int> &moves) {
    vector<int> g = grundy(*max_element(piles.begin(), piles.end()), moves);
    int x = 0;
    for (int p : piles) x ^= g[p];
    return x != 0;
}

// misere(piles): first player wins nim where taking the last stone loses O(n)
bool misere(const vector<int> &piles) {
    int x = 0;
    for (int p : piles) x ^= p;
    if (*max_element(piles.begin(), piles.end()) > 1) return x != 0;
    return x == 0;
}
