// Totient: phi(n) = number of k <= n with gcd(k, n) = 1 | O(sqrt(n))
int totient(int n) {
    int phi = n;
    for (int i = 2; i * i <= n; ++i) if (n % i == 0) {
        phi -= phi / i;
        while (n % i == 0) n /= i;
    }
    if (n > 1) phi -= phi / n;
    return phi;
}

// Totient Sieve: phi[i] = phi(i) for i <= n | O(n log log n) | S(n)
vector<int> totient_sieve(int n) {
    vector<int> phi(n + 1);
    iota(phi.begin(), phi.end(), 0);
    for (int i = 2; i <= n; ++i) if (phi[i] == i) {
        for (int j = i; j <= n; j += i) phi[j] -= phi[j] / i;
    }
    return phi;
}
