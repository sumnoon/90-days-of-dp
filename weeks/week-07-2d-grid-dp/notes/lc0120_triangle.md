# LC 120: Triangle

- **Solution:** [`solutions/lc0120_triangle.cpp`](../solutions/lc0120_triangle.cpp)
- **Day:** 46 (Week 7 Thu), solved on Tue 1 Dec
- **Solved without help?** yes

A triangle of numbers has one more number in each row than the row above.
From the top, each step moves down to one of the two numbers just below:
`(i, j)` goes to `(i + 1, j)` or `(i + 1, j + 1)`. Find the smallest total of
a path to the bottom row.

## State

`calc(i, j)` = **the smallest sum of a path from `(i, j)` down to the bottom
row**, counting `(i, j)` itself.

## Transition

```cpp
return memo[i][j] = tr[i][j] + min(calc(i + 1, j, n, m, tr), calc(i + 1, j + 1, n, m, tr));
```

Pay for this cell, then take the cheaper of the two cells below.

## Base case

On the bottom row there's nowhere left to go, so the answer is the cell
itself.

There's no off-the-grid check: from `(i, j)` with `j <= i`, both
`(i + 1, j)` and `(i + 1, j + 1)` are inside row `i + 1`, which has `i + 2`
cells.

## Why "from here down" is the easy direction

Going down, every cell has exactly two cells below it, and every path ends
somewhere on the bottom row. Counting from the top instead (the smallest sum
*to* `(i, j)`) means edge cells have only one cell above them, and the answer
is the smallest value across the whole bottom row rather than one cell.

Starting at the top and asking "from here down" gives a single answer,
`calc(0, 0)`. A table built the same way fills from the **last row up**: the
bottom row is the base case, and each row only needs the row below, so one
row of n numbers is enough.

## Complexity

n(n + 1)/2 cells, each worked out once with O(1) work: **O(n²)** time and
space for the memo. The recursion goes n = 200 calls deep at most.

## Small notes on the code

- **`visited` instead of a −1 sentinel.** Values go down to −10⁴, so a real
  answer can be −1, or any other number. A separate `bool visited[][]` is the
  safe way to mark a cell as worked out.
- The sums stay between −2 × 10⁶ and 2 × 10⁶ (200 rows × 10⁴), far inside an
  `int`. The tests used `-ftrapv`, which aborts on any signed overflow.
- `m` (the length of the top row, always 1) is passed down but never used.
- `memo` and `visited` together are about 210 KB, so the test `main` puts the
  `Solution` on the heap with `make_unique`.

## Tested

- LeetCode's two examples
- LeetCode's limits: 200 rows of all 10⁴, all −10⁴, all −1 and all 0
- 5,000 random triangles of 1–12 rows, checked against a brute force that
  tries every path; half with values −3..3, so lots of ties
- 200 random triangles of 200 rows, values −10⁴..10⁴, checked against a
  bottom-up table

## Key insight

Ask "the cheapest path from here down": every cell has exactly two cells below it and the answer is just `calc(0, 0)`. Negative values mean −1 can be a real answer, so mark cached cells with a separate `visited` array.
