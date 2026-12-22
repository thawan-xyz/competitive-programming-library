# Stress: runs main and brute on random inputs until their answers differ
# Use: g++ main.cpp -o main && g++ brute.cpp -o brute && g++ gen.cpp -o gen
#   then bash stress.sh
# Note: prints the seed i and the failing input, ./gen i makes it again
# Note: cat a b shows both answers of the failing test
# Note: keep n and the values small, the brute stays fast
# gen.cpp: a random input of the problem, from the seed argv[1]
#   mt19937_64 rng;
#   int rnd(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
#   signed main(signed argc, char *argv[]) {
#       rng.seed(atoi(argv[1]));
#       int n = rnd(1, 8);
#       cout << n << '\n';
#       for (int i = 0; i < n; ++i) cout << rnd(-10, 10) << ' ';
#   }
for i in {1..1000}; do
    ./gen $i > in
    ./main < in > a
    ./brute < in > b
    diff -w a b > /dev/null || { echo $i; cat in; break; }
done
