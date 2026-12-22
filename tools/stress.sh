# Stress: finds a test where main and brute disagree by running both on many random inputs
#
# Use: compile the three programs first, then run this script in the terminal
#   g++ main.cpp -o main && g++ brute.cpp -o brute && g++ gen.cpp -o gen
#   bash stress.sh
#
# How it works:
#   for each i, gen writes a random input built from the seed i into the file in
#   main and brute read the same input and write their answers into a and b
#   diff -w compares a and b ignoring spaces and line breaks, if they differ it prints i and the input and stops
#
# Tips:
#   cat a b shows both answers of the failing test, and ./gen i recreates it since the seed decides the input
#   keep the inputs small (n up to 8, values up to 10): the brute stays fast and the failing test is easy to follow
#   if nothing fails, raise the number of tests or the limits in gen before trusting main
#
# gen.cpp: change the prints to the input format of the problem
# rnd is the one of random, with rng seeded by i instead of the clock
#   #include <bits/stdc++.h>
#   using namespace std;
#   #define int long long
#
#   mt19937_64 rng;
#
#   int rnd(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
#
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
