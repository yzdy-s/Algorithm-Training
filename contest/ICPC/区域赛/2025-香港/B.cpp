#include <bits/stdc++.h>
using namespace std;
#define int long long
#define PII pair<int, int>

int n;
const int MAXN = 3007;
vector<PII> adj[MAXN];

int dp[MAXN][2 * MAXN][3];
int g[2 * MAXN][3];
int res[2*MAXN];
int siz[MAXN];
int we[MAXN];

void dfs(int x, int fa) {
    for (auto &[son, w] : adj[x]) {
        if (son == fa) continue;
        dfs(son, x);

        
        we[x] += w + we[son];
        for (int i = 2 * n; i >= 0; i--) {
            g[i][0] = dp[x][i][0];
            g[i][1] = dp[x][i][1];
            g[i][2] = dp[x][i][2];
        }


        for (int i = 2 * siz[x] - 2; i >= 0; i--) {
            for (int j = 2 * siz[son] - 2; j >= 0; j--) {
                g[i + j + 1][1] = max(g[i + j + 1][1], dp[x][i][0] + dp[son][j][1] + w);
                g[i + j + 1][2] = max(g[i + j + 1][2], dp[x][i][1] + dp[son][j][1] + w);
                g[i + j + 1][1] = max(g[i + j + 1][1], dp[x][i][0] + dp[son][j][0] + w);
                g[i + j + 1][2] = max(g[i + j + 1][2], dp[x][i][1] + dp[son][j][0] + w);
            }
        }
        for (int i = 2 * siz[x] - 2; i >= 0; i--) {
            g[i + 2 * siz[son]][0] = max(g[i + 2 * siz[son]][0], dp[x][i][0] + we[son] * 2 + w * 2);
            g[i + 2 * siz[son]][1] = max(g[i + 2 * siz[son]][1], dp[x][i][1] + we[son] * 2 + w * 2);
            g[i + 2 * siz[son]][2] = max(g[i + 2 * siz[son]][2], dp[x][i][2] + we[son] * 2 + w * 2);
        }



        for (int i = 2 * n; i >= 0; i--) {
            dp[x][i][0] = g[i][0];
            dp[x][i][1] = g[i][1];
            dp[x][i][2] = g[i][2];
        }
        siz[x] += siz[son];
    }
}


void solve() {
    cin >> n;
    for (int i = 0; i <= n; i++) {
        adj[i].clear();
        siz[i] = 1;
        we[i] = 0;
        dp[i][0][0] = dp[i][0][1] = dp[i][0][2] = 0;
        for (int j = 1; j <= 2 * n + 7; j++) {
            dp[i][j][0] = -1e18;
            dp[i][j][1] = -1e18;
            dp[i][j][2] = -1e18;
            res[j] = 0;
        }
    }

    for (int i = 1; i < n; i++) {
        int u, v, w;cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    dfs(1, 0);
    // cout << 1 << endl;return;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= 2 * siz[i] - 2; j++) {
            res[j] = max(res[j], dp[i][j][0]);
            res[j] = max(res[j], dp[i][j][1]);
            res[j] = max(res[j], dp[i][j][2]);
        }
    }
    for (int i = 0; i <= 2 * n - 2; i++) cout << 2 * we[1] - res[i] << ' ';
    cout << endl;
}


signed main() {
    int T;cin >> T;
    while (T--) solve();
}