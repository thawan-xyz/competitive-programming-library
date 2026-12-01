// Hanoi: prints the moves "from to" that take n disks from peg from to peg to, using aux as the extra peg
// Time: O(2^n) | Space: O(n)
// Note: 2^n - 1 moves, the minimum possible, and disk i (1 the smallest) moves 2^(n - i) times
void hanoi(int n, int from, int to, int aux) {
    if (n == 0) return;
    hanoi(n - 1, from, aux, to);
    cout << from << ' ' << to << '\n';
    hanoi(n - 1, aux, to, from);
}
