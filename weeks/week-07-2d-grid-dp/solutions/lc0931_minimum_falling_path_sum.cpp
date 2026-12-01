// Week 7 Friday: LC 931 Minimum Falling Path Sum, memoized from the top
#include <algorithm>
#include <climits>
#include <iostream>
#include <memory>
#include <random>
#include <vector>
using namespace std;

class Solution {
   public:
    int memo[110][110];
    int INF = 1e9;
    // calc(i, j) = the smallest sum of a falling path from (i, j) down to the last row; INF off the grid.
    int calc(int i, int j, int n, int m, vector<vector<int>>& matrix) {
        if (i < 0 || i >= n || j < 0 || j >= m) return INF;
        if (memo[i][j] != INF) return memo[i][j];
        if (i == n - 1) return matrix[i][j];

        return memo[i][j] = matrix[i][j] +
                            min({calc(i + 1, j - 1, n, m, matrix), calc(i + 1, j, n, m, matrix),
                                 calc(i + 1, j + 1, n, m, matrix)});
    }
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();

        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= m; ++j) {
                memo[i][j] = INF;
            }
        }
        int ans = INF;
        for (int i = 0; i < m; ++i) {
            ans = min(ans, calc(0, i, n, m, matrix));
        }

        return ans;
    }
};

// Reference for small matrices: try every falling path from (i, j).
int brute(const vector<vector<int>>& a, int i, int j) {
    int n = a.size();
    if (i == n - 1) return a[i][j];
    int best = INT_MAX;
    for (int d = -1; d <= 1; ++d)
        if (j + d >= 0 && j + d < n) best = min(best, brute(a, i + 1, j + d));
    return a[i][j] + best;
}

// Reference for big matrices: bottom-up from the last row, one row at a time.
int bottomUp(const vector<vector<int>>& a) {
    int n = a.size();
    vector<int> below = a.back();
    for (int i = n - 2; i >= 0; --i) {
        vector<int> row(n);
        for (int j = 0; j < n; ++j) {
            int best = below[j];
            if (j > 0) best = min(best, below[j - 1]);
            if (j + 1 < n) best = min(best, below[j + 1]);
            row[j] = a[i][j] + best;
        }
        below = row;
    }
    return *min_element(below.begin(), below.end());
}

vector<vector<int>> randomMatrix(int n, mt19937& rng, int r) {
    vector<vector<int>> a(n, vector<int>(n));
    for (auto& row : a)
        for (int& x : row) x = (int)(rng() % (2 * r + 1)) - r;
    return a;
}

int failed = 0, tested = 0;
void check(Solution& s, vector<vector<int>> a, int want, const char* name) {
    ++tested;
    if (s.minFallingPathSum(a) != want) {
        ++failed;
        cout << "FAIL on " << name << " (" << a.size() << " x " << a.size() << ")" << endl;
    }
}

int main() {
    auto s = make_unique<Solution>();
    check(*s, {{2, 1, 3}, {6, 5, 4}, {7, 8, 9}}, 13, "example 1");
    check(*s, {{-19, 57}, {-40, -5}}, -59, "example 2");
    check(*s, {{7}}, 7, "1 x 1");
    // LeetCode's limits: up to 100 x 100, values -100..100, so sums stay within +-10^4.
    check(*s, vector<vector<int>>(100, vector<int>(100, 100)), 10000, "100 x 100 all 100");
    check(*s, vector<vector<int>>(100, vector<int>(100, -100)), -10000, "100 x 100 all -100");

    mt19937 rng(931);
    for (int k = 0; k < 3000; ++k) {                   // small matrices, half with values -3..3 for lots of ties
        int n = 1 + rng() % 7;
        auto a = randomMatrix(n, rng, (k % 2) ? 3 : 100);
        int want = INT_MAX;
        for (int j = 0; j < n; ++j) want = min(want, brute(a, 0, j));
        check(*s, a, want, "small random matrix");
    }
    for (int k = 0; k < 300; ++k) {                    // up to 100 x 100
        auto a = randomMatrix(1 + rng() % 100, rng, 100);
        check(*s, a, bottomUp(a), "large random matrix");
    }
    cout << tested << " matrices: " << (failed ? "some FAILED" : "all match the reference") << endl;
    return failed != 0;
}
