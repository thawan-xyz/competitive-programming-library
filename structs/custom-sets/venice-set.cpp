// Venice Set: multiset that adds x to every element at once
struct venice_set {
    int add = 0;
    multiset<int> s;

    void insert(int x) { s.insert(x - add); }

    // remove one x, if any | O(log n)
    void remove(int x) {
        auto it = s.find(x - add);
        if (it != s.end()) s.erase(it);
    }

    // every element += x | O(1)
    void update(int x) { add += x; }

    // not empty | min element | O(1)
    int min() { return *s.begin() + add; }
};
