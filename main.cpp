// Problem 127 - 卡牌大师 (Burst Balloons variant)
// Interval DP with virtual boundaries value 1
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    if (n == 0) { cout << 0 << "\n"; return 0; }

    // Add sentinel 1 at both ends
    vector<long long> b(n + 2, 1);
    for (int i = 0; i < n; ++i) b[i + 1] = a[i];
    int m = n + 2;

    vector<vector<long long>> dp(m, vector<long long>(m, 0));
    // dp[i][j] = max value obtainable by burning cards strictly between i and j
    for (int len = 2; len < m; ++len) {      // interval length
        for (int i = 0; i + len < m; ++i) {  // left boundary
            int j = i + len;                 // right boundary
            long long best = 0;
            for (int k = i + 1; k < j; ++k) {
                long long val = dp[i][k] + dp[k][j] + b[i] * b[k] * b[j];
                if (val > best) best = val;
            }
            dp[i][j] = best;
        }
    }

    cout << dp[0][m - 1] << '\n';
    return 0;
}

