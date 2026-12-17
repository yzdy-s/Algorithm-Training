#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define LNF 1e18
#define INF 0x3f3f3f3f
#define PII pair<int, int>

void solve(){
    set<string> res;
    int n;cin >> n;
    string s;cin >> s;
    for (int i = 1; i < n + 1; i++) {
        if (s[i] == s[i - 1]) {
            string k;
            for (int j = 0; j < n + 1; j++) {
                if (j != i) k += s[j];
            }
            // cout << k << endl;
            res.insert(k);
        }
    }
    cout << res.size() << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    int T = 1;cin >> T;
    while (T--) solve();
}