// Aggregate Queue: queue with the sum of its elements
// Warn: node() is the identity
struct aggregate_queue {
    struct node {
        int x = 0;

        // l + r, with l on the left
        node operator+(const node &r) const {
            const node &l = *this;
            return {gcd(l.x, r.x)};
        }
    };

    vector<node> in, out;
    node sum;

    int size() { return in.size() + out.size(); }

    node top() { return out.size() ? out.back() : node(); }

    // a[front] + ... + a[back] | O(1)
    node query() { return top() + sum; }

    void push(node x) { in.push_back(x), sum = sum + x; }

    // remove the front | O(1) amortized
    void pop() {
        if (out.empty()) {
            while (in.size()) out.push_back(in.back() + top()), in.pop_back();
            sum = node();
        }
        out.pop_back();
    }
};
