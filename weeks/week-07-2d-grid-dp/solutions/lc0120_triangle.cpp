// Week 7 Thursday: LC 120 Triangle, memoized from the top
#include <algorithm>
#include <cstring>
#include <iostream>
#include <memory>
#include <random>
#include <vector>
using namespace std;

class Solution {
   public:
    int memo[210][210];
    bool visited[210][210];
    // calc(i, j) = the smallest sum of a path from (i, j) down to the bottom row.
    // Values can be negative, so a separate visited array marks the cached cells instead of a -1 sentinel.
    int calc(int i, int j, int n, int m, vector<vector<int>>& tr) {
        if (i == n - 1) {
            return tr[i][j];
        }

        if (visited[i][j]) return memo[i][j];
        visited[i][j] = true;

        return memo[i][j] = tr[i][j] + min(calc(i + 1, j, n, m, tr), calc(i + 1, j + 1, n, m, tr));
    }
    int minimumTotal(vector<vector<int>>& triangle) {
        memset(visited, false, sizeof(visited));
        int n = triangle.size();
        int m = triangle[0].size();

        int ans = calc(0, 0, n, m, triangle);
        return ans;
    }
};

// Reference for small triangles: try every path.
int brute(const vector<vector<int>>& t, int i, int j) {
    if (i == (int)t.size() - 1) return t[i][j];
    return t[i][j] + min(brute(t, i + 1, j), brute(t, i + 1, j + 1));
}

// Reference for big triangles: bottom-up from the last row, in long long.
long long bottomUp(const vector<vector<int>>& t) {
    vector<long long> d(t.back().begin(), t.back().end());
    for (int i = (int)t.size() - 2; i >= 0; --i)
        for (int j = 0; j <= i; ++j) d[j] = t[i][j] + min(d[j], d[j + 1]);
    return d[0];
}

vector<vector<int>> randomTriangle(int n, mt19937& rng, int lo, int hi) {
    vector<vector<int>> t(n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j <= i; ++j) t[i].push_back(lo + (int)(rng() % (hi - lo + 1)));
    return t;
}

int failed = 0, tested = 0;
void check(Solution& s, vector<vector<int>> t, long long want, const char* name) {
    ++tested;
    if (s.minimumTotal(t) != want) {
        ++failed;
        cout << "FAIL on " << name << " (" << t.size() << " rows)" << endl;
    }
}

int main() {
    auto s = make_unique<Solution>();                  // memo + visited are about 210 KB, so keep them off the stack
    check(*s, {{2}, {3, 4}, {6, 5, 7}, {4, 1, 8, 3}}, 11, "example 1");
    check(*s, {{-10}}, -10, "example 2");
    // LeetCode's limits: up to 200 rows, values -10^4..10^4, so sums stay within +-2 * 10^6.
    for (int v : {10000, -10000, -1, 0}) {
        vector<vector<int>> t(200);
        for (int i = 0; i < 200; ++i) t[i].assign(i + 1, v);
        check(*s, t, 200LL * v, "200 equal rows");
    }

    mt19937 rng(120);
    for (int k = 0; k < 5000; ++k) {                   // small triangles, half with values -3..3 for lots of ties
        int n = 1 + rng() % 12;
        auto t = randomTriangle(n, rng, (k % 2) ? -3 : -10000, (k % 2) ? 3 : 10000);
        check(*s, t, brute(t, 0, 0), "small random triangle");
    }
    for (int k = 0; k < 200; ++k) {                    // 200 rows of random values
        auto t = randomTriangle(200, rng, -10000, 10000);
        check(*s, t, bottomUp(t), "200-row random triangle");
    }
    cout << tested << " triangles: " << (failed ? "some FAILED" : "all match the reference") << endl;
    return failed != 0;
}
