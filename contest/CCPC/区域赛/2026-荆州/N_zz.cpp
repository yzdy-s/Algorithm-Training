#include<bits/stdc++.h>
using namespace std;

#define int long long

typedef long long ll;
constexpr int N = 200015;
ll a[N], lid[N], rid[N], vis[N];
using pll = pair<ll, ll>;
using a3l = array<ll, 3>;

void solve() {
    ll n; cin >> n;
    fill(vis, vis+1+n, 0);
    
    priority_queue<pll, vector<pll>, greater<>> pq;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        pq.emplace(a[i], i);
    }
    for (int i = 1; i <= n; ++i) {
        lid[i] = i-1;
        rid[i] = i+1;
    }
    lid[1] = n; rid[n] = 1;
    a[0] = a[n]; a[n+1] = a[1];

    ll res = 0;
    vector<a3l> vres; vres.reserve(n-2);
    while (pq.size() > 2) {
        auto [val, i] = pq.top(); pq.pop();
        res += val;
        int l = lid[i], r = rid[i];
        vres.emplace_back(a3l{i, l, r});
        lid[r] = l;
        rid[l] = r;
    }
    cout << res << '\n';
    for (auto &[i, l, r] : vres) {
        cout << i << ' ' << l << ' ' << r << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    int T_ = 1; cin >> T_;
    while (T_--) solve();
    return 0;
}