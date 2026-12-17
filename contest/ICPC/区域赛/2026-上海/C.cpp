#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 1e6 + 7;
vector<int> adj[MAXN];
vector<int> dp(MAXN);
vector<int> sz(MAXN);
vector<int> w(MAXN);

int root = 1;
void dfs(int x, int fa) {
    sz[x] = w[x];
    for (auto &son : adj[x]) {
        if (son == fa) continue;
        dfs(son, x);
        sz[x] += sz[son];
        dp[x] += min(dp[son] + w[son], sz[son] - w[son]);
    }
}

int ans = 1e18;
void hg(int x, int fa) {
    for (auto &son : adj[x]) {
        if (son == fa) continue;
        
    }
}

signed main() {
    int n;cin >> n;
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1; i < n; i++) {
        int u, v;cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(root, 0);
    cout << min(dp[root][0], dp[root][1]) << endl;
    for (int i = 1; i <= n; i++) {
        cout << i << ' ' << dp[i][0] << ' ' << dp[i][1] << endl;
    }
}