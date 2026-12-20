// Mobius: mu(n) = (-1)^k if n is k distinct primes, else 0 | O(sqrt(n))
int mobius(int n) {
    int mu = 1;
    for (int i = 2; i * i <= n; ++i) if (n % i == 0) {
        n /= i;
        if (n % i == 0) return 0;
        mu = -mu;
    }
    if (n > 1) mu = -mu;
    return mu;
}

// Mobius Sieve: mu[i] = mu(i) for i <= n | O(n) | S(n)
vector<int> mobius_sieve(int n) {
    vector<int> mu(n + 1), primes;
    vector<bool> composite(n + 1);
    mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (not composite[i]) primes.push_back(i), mu[i] = -1;
        for (int p : primes) {
            if (i * p > n) break;
            composite[i * p] = true;
            if (i % p == 0) break;
            mu[i * p] = -mu[i];
        }
    }
    return mu;
}
