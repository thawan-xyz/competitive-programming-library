// Floor Ceil: integer division rounded down and up, for any signs

// floor(x, y): floor(x / y) O(1)
int floor(int x, int y) {
    return x / y - ((x ^ y) < 0 and x % y != 0);
}

// ceil(x, y): ceil(x / y) O(1)
int ceil(int x, int y) {
    return x / y + ((x ^ y) >= 0 and x % y != 0);
}
