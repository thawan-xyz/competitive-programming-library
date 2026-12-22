// Random: rng seeded by the clock, rng() gives a random 64-bit number
auto epoch = chrono::steady_clock::now().time_since_epoch();
mt19937_64 rng(epoch.count());

// rnd(l, r): random x in [l, r] O(1)
int rnd(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
