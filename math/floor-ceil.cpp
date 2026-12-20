// floor(x / y) for any signs | O(1)
int floor(int x, int y) {
    return x / y - ((x ^ y) < 0 and x % y != 0);
}

// ceil(x / y) for any signs | O(1)
int ceil(int x, int y) {
    return x / y + ((x ^ y) >= 0 and x % y != 0);
}
