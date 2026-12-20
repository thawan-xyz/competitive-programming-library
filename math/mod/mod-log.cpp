// Discrete Log: min x with a^x % m = b % m, or -1 | O(sqrt(m) log m)
int mod_log(int a, int b, int m) {
    a %= m, b %= m;
    int k = 1, steps = 0;
    for (int g = gcd(a, m); g > 1; g = gcd(a, m)) {
        if (b == k) return steps;
        if (b % g != 0) return -1;
        b /= g, m /= g, steps++;
        k = k * (a / g) % m;
    }
    int n = sqrt(m) + 1, giant = 1;
    for (int i = 0; i < n; ++i) giant = giant * a % m;
    map<int, int> baby;
    for (int q = 0, cur = b; q <= n; ++q) {
        baby[cur] = q, cur = cur * a % m;
    }
    for (int p = 1, cur = k; p <= n; ++p) {
        cur = cur * giant % m;
        if (baby.count(cur)) return n * p - baby[cur] + steps;
    }
    return -1;
}
