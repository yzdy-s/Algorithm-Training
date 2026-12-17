#include<bits/stdc++.h>
using namespace std;
#define int long long

vector<pair<int, int>> nxd;
const int N = 1e6 + 7;
vector<int> b(N), c(N);
vector<int> p(N), op(N);

int n;

void gb(int l, int r) {
    if (l == r) return;    
    int mid = l + r >> 1;
    gb(l, mid);
    gb(mid + 1, r);
    int i = l, j = mid + 1;
    // cout << l << ' ' << r << ' ' << mid << endl;
    int pos = l;
    // while (i <= mid || j <= r) {
    while (pos <= r) {
        if (i > mid) {
            b[pos++] = p[j];
            j++;
        } else if (j > r) {
            b[pos++] = p[i];
            i++;
        } else {
            if (p[i] > p[j]) {
                for (int k = i; k <= mid; k++) nxd.push_back({p[k], p[j]});
                b[pos++] = p[j];
                j++;
            } else {
                b[pos++] = p[i];
                i++;
            }
        }
    }
    // for (int k = l; k <= r; k++) {
    //     cout << b[k] << " \n"[k == r];
    // }

    for (int k = l; k <= r; k++) p[k] = b[k];
}

int ft[N];
inline void mdf(int pos, int k) {
    while (pos > 0) { ft[pos] += k; pos -= pos & -pos; }
}
inline int qry(int pos) {
    int t = 0;
    while (pos <= n) { t += ft[pos]; pos += pos & -pos; }
    return t;
}

int fa[N], rk[N], invs[N], tot[N], sz[N], maxx[N], maxid[N];
inline int findrt(int u) {
    return fa[u] == u ? u : fa[u] = findrt(fa[u]);
}
inline bool merge(int a, int b) {
    a = findrt(a);
    b = findrt(b);
    if (a == b) {
        ++invs[b];
        return 0;
    }

    if (rk[a] == rk[b]) ++rk[b];
    else if (rk[a] > rk[b]) swap(a, b);
    fa[a] = b;
    
    invs[b] += invs[a] + 1;

    sz[b] += sz[a];
    if (maxx[a] > maxx[b]) {
        maxx[b] = maxx[a];
        maxid[b] = maxid[a];
    }
    tot[b] += tot[a];

    return 1;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) { cin >> op[i]; p[i] = op[i]; } 
    for (int i = 1; i <= n; ++i) {
        cin >> c[i];
        maxid[i] = fa[i] = i;
        invs[i] = 0;
        sz[i] = 1;
        tot[i] = maxx[i] = c[i];
    }

    int cntnxd = 0;
    for (int i = 1; i <= n; ++i) {
        cntnxd += qry(p[i]);
        mdf(p[i], +1);
    }

    if (cntnxd > n) return cout << "-1\n", void();

    // gb(1, n);
    // for (int i = 1; i <= n; i++) cout << p[i] << " \n"[i == n];
    // for (auto [l, r] : nxd) {
    //     cout << l << ' ' << r << "\n";
    // }

    for (int j = 2; j <= n; ++j) {
        int i = j;
        while (i > 1 && p[i] < p[i-1]) {
            nxd.emplace_back(p[i-1], p[i]);
            swap(p[i-1], p[i]);
            --i;
        }
    }

    vector<vector<int>> adj(n + 1);
    vector<int> deg(n + 1);
    for (auto [u, v] : nxd) {
        merge(u, v);
        int rt = findrt(u);

        if (invs[rt] > sz[rt]) return cout << "-1\n", void();
        adj[u].emplace_back(v);
        adj[v].emplace_back(u);
        ++deg[u]; ++deg[v];
    }
    
    int res = 0;

    vector<int> vis(n + 1);
    for (int i = 1; i <= n; ++i) {
        if (fa[i] != i) continue;
        if (invs[i] == sz[i]) res += tot[i];
        else if (invs[i] == sz[i] - 1) {
            res += tot[i] - maxx[i];
            vis[maxid[i]] = 2;
        }
    }

    vector<int> dpfa(n + 1);
    queue<int> qu;
    for (int i = 1; i <= n; ++i) {
        if (deg[i] == 1) qu.emplace(i);
    }


    while (qu.size()) {
        int u = qu.front(); qu.pop();
        if (vis[u] == 2) continue;

        for (int v : adj[u]) {
            if (vis[v] == 2) {
                dpfa[u] = v;
                continue;
            }
            if (dpfa[v] == u) continue;
            dpfa[u] = v;
            --deg[v];
            if (deg[v] == 1) qu.emplace(v);
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (dpfa[i] == 0 && deg[i] == 2) {
            qu.emplace(i);
            while (qu.size()) {
                int u = qu.front(); qu.pop();
                for (int v : adj[u]) {
                    if (deg[v] != 2) continue;
                    if (dpfa[v] == u) continue;
                    dpfa[u] = v;
                    if (dpfa[v]) continue;
                    qu.emplace(v);
                    break;
                }
            }
        }
    }

    cout << res << '\n';
    cout << nxd.size() << '\n';

    for (int i = 1; i <= n; ++i) p[i] = op[i];

    for (int j = 2; j <= n; ++j) {
        int i = j;
        while (i > 1 && p[i] < p[i-1]) {
            cout << i - 1 << ' ';
            if (dpfa[p[i]] == p[i-1]) cout << p[i] << '\n';
            else                      cout << p[i-1] << '\n';
            swap(p[i-1], p[i]);
            --i;
        }
    }
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    int T = 1;
    // cin >> T;
    while (T--) solve();
    return 0;
}