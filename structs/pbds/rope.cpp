// Rope: array r that cuts and pastes blocks
// r.insert(i, x): x (a value or a rope) enters at i O(log n)
// r.erase(i, k): removes r[i..i+k-1] O(log n)
// r.substr(i, k): rope with r[i..i+k-1] O(log n)
// r[i] reads, r.mutable_reference_at(i) = x writes O(log n)
// Note: copying a rope is O(1), so old versions are free
#include <ext/rope>
using namespace __gnu_cxx;

// move_block(r, l, k, i): r[l..l+k-1] moves to position i of the rest O(log n)
void move_block(rope<int> &r, int l, int k, int i) {
    rope<int> block = r.substr(l, k);
    r.erase(l, k);
    r.insert(i, block);
}
