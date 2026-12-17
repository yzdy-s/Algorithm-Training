#include <bits/stdc++.h>
using namespace std;
#define int long long
void solve() {
    int n;cin >> n;
    vector<int> arr(n + 7);
    for (int i = 1; i <= n; i++) cin >> arr[i];
    sort(arr.begin() + 1, arr.begin() + 1 + n, greater<int>());
    int res = 0;
    for (int i = 1; i <= n; i++) {
        arr[i] += arr[i - 1] + arr[i + 1];
    }
    for (int i = 1; i <= n; i++) res += arr[i];
    cout << res << endl;
}


signed main() {
    int T;cin >> T;
    while (T--) solve();
}