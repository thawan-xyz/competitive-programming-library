// 2-SAT: values of n booleans that satisfy clauses on two literals
// two_sat(n): n variables, no clauses | O(n) | S(n)
// disjunction(a, b): a or b | O(1)
// conjunction(a, b): a and b | O(1)
// not_equal(a, b): a != b | O(1)
// implication(a, b): a -> b | O(1)
// equal(a, b): a == b | O(1)
// solve(): x[i] = value of i, or {} if impossible | O(n + m)
// Warn: needs tarjan | ~a is not a
struct two_sat {
    int n;
    vector<vector<int>> g;

    two_sat(int n): n(n), g(2 * n) {}
    int id(int a) { return a >= 0 ? 2 * a : 2 * ~a + 1; }

    void disjunction(int a, int b) {
        a = id(a), b = id(b);
        g[a ^ 1].push_back(b), g[b ^ 1].push_back(a);
    }

    void conjunction(int a, int b) {
        disjunction(a, a), disjunction(b, b);
    }

    void not_equal(int a, int b) {
        disjunction(a, b), disjunction(~a, ~b);
    }

    void implication(int a, int b) { disjunction(~a, b); }
    void equal(int a, int b) { implication(a, b), implication(b, a); }

    vector<bool> solve() {
        vector<int> comp = tarjan(g);
        vector<bool> x(n);
        for (int i = 0; i < n; ++i) {
            if (comp[2 * i] == comp[2 * i + 1]) return {};
            x[i] = comp[2 * i] > comp[2 * i + 1];
        }
        return x;
    }
};
