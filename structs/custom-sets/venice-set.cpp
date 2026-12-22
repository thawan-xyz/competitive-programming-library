// Venice Set: multiset that adds x to every element at once
// remove(x): remove one x, if any | O(log n)
// update(x): every element += x | O(1)
// min(): not empty | min element | O(1)
struct venice_set {
    int add = 0;
    multiset<int> s;

    void insert(int x) { s.insert(x - add); }

    void remove(int x) {
        auto it = s.find(x - add);
        if (it != s.end()) s.erase(it);
    }

    void update(int x) { add += x; }
    int min() { return *s.begin() + add; }
};
