#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define LNF 1e18
#define INF 0x3f3f3f3f
#define PII pair<int, int>
 
void solve(){
    int n;cin >> n;
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) cin >> arr[i];
    arr[0] = LNF;
    int res = 0;
    map<int, int> pos;
    int l = 1;
    int fr = 0;
    for (int r = 1; r <= n; r++) {
        if (pos[arr[r]] != 0)  {
            // cout << pos[arr[r]] << ' ' << r << endl;
            if (arr[r] == arr[fr]) res++;
            fr = pos[arr[r]];
            for (; l <= pos[arr[r]]; l++) pos[arr[l]] = 0;
            res++;
        }
        pos[arr[r]] = r;
    }

    cout << res << endl;
}
 
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    int T = 1;cin >> T;
    while (T--) solve();
}