/*
Hanoi: prints the moves of n disks from peg from to peg to | O(2^n)
Note: 2^n - 1 moves, the minimum | disk i of 1..n moves 2^(n - i) times
*/
void hanoi(int n, int from, int to, int aux) {
    if (n == 0) return;
    hanoi(n - 1, from, aux, to);
    cout << from << ' ' << to << '\n';
    hanoi(n - 1, aux, to, from);
}
