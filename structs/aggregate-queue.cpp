// Aggregate Queue: queue that keeps the sum of its elements
// Time: O(1) amortized per operation | Space: O(N)
// Note: + only needs to be associative, no inverse (gcd, min, matrix)
// Note: node() must be the identity | query() = front + ... + back
struct node {
    int x = 0;

    node operator+(const node &o) const { return {gcd(x, o.x)}; }
};

struct aggregate_queue {
    vector<node> in, out;
    node sum_in;

    int size() { return in.size() + out.size(); }
    node top() { return out.size() ? out.back() : node(); }
    node query() { return top() + sum_in; }
    void push(node v) { in.push_back(v), sum_in = sum_in + v; }

    void pop() {
        if (out.empty()) {
            while (in.size()) {
                out.push_back(in.back() + top()), in.pop_back();
            }
            sum_in = node();
        }
        out.pop_back();
    }
};
