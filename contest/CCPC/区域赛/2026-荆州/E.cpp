#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n, m, k;cin >> n >> m >> k;
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) cin >> arr[i];
    sort(arr.begin() + 1, arr.end());
    int pos = m;
    
}

signed main() {
    int T = 1; // cin >> T;
    while (T--) solve();
}