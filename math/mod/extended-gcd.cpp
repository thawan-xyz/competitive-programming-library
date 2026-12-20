// Extended GCD: {x, y} with a * x + b * y = gcd(a, b) | O(log min(a, b))
// Note: every solution is {x + t * b / g, y - t * a / g} for any t, with g = gcd(a, b)
pair<int, int> extended_gcd(int a, int b) {
    if (b == 0) return {1, 0};
    auto [x, y] = extended_gcd(b, a % b);
    return {y, x - (a / b) * y};
}
