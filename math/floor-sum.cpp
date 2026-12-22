// Floor Sum: n >= 0, c >= 1 | sum of floor((a * i + b) / c) for 0 <= i < n O(log c)
int floor_sum(int n, int a, int b, int c) {
    if (n == 0) return 0;
    int x = (a % c + c) % c, y = (b % c + c) % c;
    int r = n * (n - 1) / 2 * ((a - x) / c) + n * ((b - y) / c);
    int t = x * n + y;
    return r + floor_sum(t / c, c, t % c, x);
}

// floor_sum_range(l, r, a, b, c): the same sum for l <= i < r O(log c)
int floor_sum_range(int l, int r, int a, int b, int c) {
    return floor_sum(r - l, a, a * l + b, c);
}
