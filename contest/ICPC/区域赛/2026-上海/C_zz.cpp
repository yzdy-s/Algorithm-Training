#include<bits/stdc++.h>
using namespace std;
#define int long long

typedef long long ll;
constexpr int N = 1000006;
constexpr ll INF64 = 0x7fff'ffff'ffff'ffffLL;
ll w[N], dp[N], f[N], fa[N], sz[N];

ll n;
vector<vector<int>> adj;

void dfs111(int u) {
    dp[u] = w[u];
    sz[u] = w[u];

    for (int v : adj[u]) {
        if (v == fa[u]) continue;
        fa[v] = u;
        dfs111(v);
        sz[u] += sz[v];
        dp[u] += min(dp[v], sz[v] - w[v]);
    }
}

void dfs222(int u) {   
    for (int v : adj[u]) {
        if (v == fa[u]) continue;
        f[v] = min(sz[1] - sz[v] - w[u], dp[u] + f[u] - min(dp[v], sz[v] - w[v]));
        dfs222(v);
    }
}

void solve() {
    int n; cin >> n;
    adj.clear();
    adj.resize(n + 1);
    ll max1 = 0LL, max2 = 0LL, tot = 0LL;
    for (int i = 1; i <= n; ++i) {
        cin >> w[i];
        tot += w[i];
        max1 = max(max1, w[i]);
    }

    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        adj[u].emplace_back(v);
        adj[v].emplace_back(u);
        max2 = max(max2, w[u] + w[v]);
    }

    if (n <= 2) return cout << "0\n", void();

    fa[1] = 0; ////
    dfs111(1);
    f[1] = 0; ////
    dfs222(1);

    ll res = INF64;
    for (int i = 1; i <= n; ++i) res = min(res, dp[i] + f[i]);

    res = min(res, tot - max1);
    res = min(res, tot - max2);

    cout << res << '\n';
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    int T_ = 1;
    // cin >> T_;
    while (T_--) solve();
    return 0;
}