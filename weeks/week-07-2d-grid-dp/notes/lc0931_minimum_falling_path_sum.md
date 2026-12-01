# LC 931: Minimum Falling Path Sum

- **Solution:** [`solutions/lc0931_minimum_falling_path_sum.cpp`](../solutions/lc0931_minimum_falling_path_sum.cpp)
- **Day:** 47 (Week 7 Fri), solved on Wed 2 Dec
- **Solved without help?** yes

In an n × n matrix, a falling path starts anywhere in the first row and moves
down one row at a time, to the cell directly below or one of its two diagonal
neighbours. Find the smallest sum of a falling path.

## State

`calc(i, j)` = **the smallest sum of a falling path from `(i, j)` down to the
last row**, counting `(i, j)` itself. Off the grid it's `INF`.

## Transition

```cpp
return memo[i][j] = matrix[i][j] +
                    min({calc(i + 1, j - 1, n, m, matrix), calc(i + 1, j, n, m, matrix),
                         calc(i + 1, j + 1, n, m, matrix)});
```

[LC 120](lc0120_triangle.md) with three cells below instead of two. Pay for
this cell, then take the cheapest of the three below.

## Base cases

- **Off the grid:** `INF`, so `min` never picks a diagonal that falls off the
  left or right edge. The cell straight below always exists, so the `min` is
  never `INF` itself.
- **Last row:** the cell's own value.

## Starting anywhere

Unlike LC 120, there's no single top cell: a path can start in any column of
the first row. `minFallingPathSum` tries `calc(0, j)` for every `j` and keeps
the smallest. The memo is shared between those calls, so it's still
O(n²) in total.

## Complexity

n² cells, each worked out once with 3 choices: **O(n²)** time and space. The
recursion goes n = 100 calls deep at most.

## Small notes on the code

- **`INF` as both "off the grid" and "not worked out yet".** That's safe here
  because a real answer is between −10⁴ and 10⁴ (100 rows × 100), so it can
  never be 10⁹. LC 120 needed a `visited` array because −1 could be a real
  answer; any number outside the possible range works as a sentinel.
- `matrix[i][j] + INF` never happens, since the `min` always includes the cell
  straight below. So nothing comes close to overflowing; the tests used
  `-ftrapv` to make sure.
- The last row returns before it's stored in `memo`. That's fine: it's one
  array read anyway.
- The reset loop goes to `<= n` and `<= m`, one row and column more than it
  needs, still inside the 110 × 110 array.

## Tested

- LeetCode's two examples and a 1 × 1 matrix
- LeetCode's limits: 100 × 100 of all 100 and all −100
- 3,000 random matrices up to 7 × 7, checked against a brute force that tries
  every falling path; half with values −3..3, so lots of ties
- 300 random matrices up to 100 × 100, checked against a bottom-up table

## Key insight

LC 120 with three cells below and a start anywhere on the top row: return `INF` off the grid so `min` ignores the missing diagonals, and take the best `calc(0, j)` over every column.
