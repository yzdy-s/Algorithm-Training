#include <bits/stdc++.h>
using namespace std;
#define int long long

using pii = pair<int, int>;

void solve() {
    int n;cin>>n;
    vector<int> arr(2 * n + 1);
    int mn = 1e9 + 7;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        arr[i + n] = arr[i];
        mn = min(mn, arr[i]);
    }

    map<int, pair<int, int>> mp; // {st, {ed, mx}}

    for (int i = 1; i <= n; i++) {
        if (arr[i] == mn) {
            mp[i] = {i, arr[i]};
        }
    }
    
    vector<int> vis(2 * n + 1, 0);

    while (mp.size() > 1) {
        mn = 1e9 + 7;
        for (auto &[st, pii] : mp) {
            int ed = pii.first;
            int mx = pii.second;
            int n_mx = max(mx, arr[ed + 1]);
            mn = min(mn, n_mx);
        }
        vector<int> sc;
        for (auto [st, pii] : mp) {
            int ed = pii.first;
            int mx = pii.second;
            int n_mx = max(mx, arr[ed + 1]);
            if (n_mx != mn) sc.push_back(st);
            else {
                mp[st] = {ed + 1, mn};
                if (vis[ed + 1]) sc.push_back(ed + 1);
                vis[ed + 1] = 1;
            }
        }

        for (auto &i : sc) mp.erase(i);
    }

    int st = (*mp.begin()).first;
    int cur = 0;
    for (int i = st; i < st + n; i++) {
        cur = max(cur, arr[i]);
        cout << cur << ' ';
    }
    cout << endl;
}


signed main() {
    int T;cin >> T;
    while (T--) solve();
}