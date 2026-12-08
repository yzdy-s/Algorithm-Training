#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;cin >> n;
    string s;cin >> s;
    s = "#" + s;
    vector<vector<int>> dp(n + 1, vector<int>(2, 0));
    for (int i = 2; i <= n; i++) {
        dp[i][0] = dp[i - 1][0] + (s[i - 1] == s[i]);
        if (i >= 3) dp[i][0] = max(dp[i][0], dp[i - 1][1] + (s[i - 2] == s[i]));

        if (i >= 3) dp[i][1] = dp[i - 2][0] + (s[i - 2] == s[i]);
        if (i >= 4) dp[i][1] = max(dp[i][1], dp[i - 2][1] + (s[i - 3] == s[i]));
        dp[i][1] += (s[i - 1] == s[i]);
    }

    cout << max(dp[n][0], dp[n][1]) << endl;
}

signed main() {
    int T = 1; cin >> T;
    while (T--) solve();
}