#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n, k;cin >> n >> k;
    string s;cin >> s;
    int i = 0, j = n - 1;
    int cnt = 0;
    while (i < j) {
        while (i < n && s[i] == '0') i++;
        while (j >= 0 && s[j] == '1') j--;
        cnt++;
        if (i < j && cnt <= k / 2) swap(s[i], s[j]);
        i++, j--;
    }
    cout << s << endl;
    
}

signed main() {
    int T = 1;cin >> T;
    while (T--) solve();
}