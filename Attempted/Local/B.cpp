#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define LNF 1e18
#define INF 0x3f3f3f3f
#define PII pair<int, int>

void solve(){
    int n, k;cin >> n >> k;
    vector<int> ans;
    for (int i = 1; i <= n + 1; i++) {
        if (i == 1) ans.push_back(1);
        else if (i == 2) ans.push_back(3);
        else ans.push_back(ans.back() * 2);
    }
    if (ans.size() < k) cout << "NO" << endl;
    else {
        cout << "YES" << endl;
        cout << ans.size() << endl;
        for (auto &i : ans) cout << i << ' ';
        cout << endl;
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    int T = 1;cin >> T;
    while (T--) solve();
}