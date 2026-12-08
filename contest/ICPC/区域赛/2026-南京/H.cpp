#include<bits/stdc++.h>
using namespace std;
#define int long long
#define PII pair<int, int>

constexpr int MOD = 998'244'353;
constexpr int N = 500005;
typedef long long ll;

ll invv[N], fac[N], ifac[N];
inline ll C(ll n, ll m) {
    return fac[n] * ifac[m] % MOD * ifac[n-m] % MOD;
}

ll qpw(ll a, ll b) {
    ll res = 1;
    a %= MOD;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}
inline ll inv(ll x) { return qpw(x, MOD - 2); }


// ==========================================
// 线段树 (Segment Tree)
// ==========================================
class SegmentTree {
private:
    int n;
    int MOD;
    vector<int> tree_sum;
    vector<int> tree_max;
    vector<int> lazy;
    const int LNF = 1e18; 

    void build(int p, int l, int r, const vector<int>& arr) {
        if (l == r) {
            tree_sum[p] = arr[l] % MOD;
            tree_max[p] = arr[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(2 * p, l, mid, arr);
        build(2 * p + 1, mid + 1, r, arr);
        
        tree_sum[p] = (tree_sum[2 * p] + tree_sum[2 * p + 1]) % MOD;
        tree_max[p] = max(tree_max[2 * p], tree_max[2 * p + 1]);
    }

    void pushdown(int p, int l, int r) {
        if (lazy[p] == 0) return;
        
        int mid = (l + r) >> 1;
        int val = lazy[p];

        lazy[2 * p] += val;
        lazy[2 * p + 1] += val;
        
        tree_max[2 * p] += val;
        tree_max[2 * p + 1] += val;
        
        tree_sum[2 * p] = (tree_sum[2 * p] + (mid - l + 1) * (val % MOD)) % MOD;
        tree_sum[2 * p + 1] = (tree_sum[2 * p + 1] + (r - mid) * (val % MOD)) % MOD;
        
        lazy[p] = 0;
    }

    void change(int p, int l, int r, int x, int y, int num) {
        if (x <= l && r <= y) {
            tree_max[p] += num;
            tree_sum[p] = (tree_sum[p] + (r - l + 1) * (num % MOD)) % MOD;
            lazy[p] += num;
            return;
        }
        pushdown(p, l, r);
        int mid = (l + r) >> 1;
        if (x <= mid) change(2 * p, l, mid, x, y, num);
        if (y >= mid + 1) change(2 * p + 1, mid + 1, r, x, y, num);
        
        tree_max[p] = max(tree_max[2 * p], tree_max[2 * p + 1]);
        tree_sum[p] = (tree_sum[2 * p] + tree_sum[2 * p + 1]) % MOD;
    }

    int calc_sum(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return tree_sum[p];
        pushdown(p, l, r);
        
        int res = 0;
        int mid = (l + r) >> 1;
        if (x <= mid) res = (res + calc_sum(2 * p, l, mid, x, y)) % MOD;
        if (y >= mid + 1) res = (res + calc_sum(2 * p + 1, mid + 1, r, x, y)) % MOD;
        return res;
    }

    int calc_max(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return tree_max[p];
        pushdown(p, l, r);
        
        int res = -LNF; 
        int mid = (l + r) >> 1;
        if (x <= mid) res = max(res, calc_max(2 * p, l, mid, x, y));
        if (y >= mid + 1) res = max(res, calc_max(2 * p + 1, mid + 1, r, x, y));
        return res;
    }

    int query_first(int p, int l, int r, int x, int y, int val) {
        if (l > y || r < x || tree_max[p] < val) return -1;
        if (l == r) return l;
        
        pushdown(p, l, r);
        int mid = (l + r) >> 1;
        
        int res = query_first(2 * p, l, mid, x, y, val);
        if (res == -1) res = query_first(2 * p + 1, mid + 1, r, x, y, val);
        return res;
    }

public:
    SegmentTree(int size, int mod = 1e18) {
        n = size;
        MOD = mod;
        tree_sum.assign(4 * n + 7, 0);
        tree_max.assign(4 * n + 7, -LNF);
        lazy.assign(4 * n + 7, 0);
    }

    void init(const vector<int>& arr) {
        build(1, 1, n, arr);
    }

    void update(int x, int y, int num) {
        if (x > y) return;
        change(1, 1, n, x, y, num);
    }

    int query_sum(int x, int y) {
        if (x > y) return 0;
        return calc_sum(1, 1, n, x, y);
    }

    int query_max(int x, int y) {
        if (x > y) return -LNF;
        return calc_max(1, 1, n, x, y);
    }

    int find_first(int x, int y, int val) {
        if (x > y) return -1;
        return query_first(1, 1, n, x, y, val);
    }
};

// ==========================================
// 树链剖分 (Heavy-Light Decomposition)
// ==========================================
struct HLD {
    int n, root, cur;
    int MOD;
    vector<vector<int>> adj;
    vector<int> arr, val;
    vector<int> fa, top, siz, dep, dfn, zSon, rnk;
    SegmentTree st;

    HLD(int n, int root, int MOD) 
        : n(n), root(root), MOD(MOD), cur(1), 
          adj(n + 1), arr(n + 1, 0), val(n + 1, 0),
          fa(n + 1, 0), top(n + 1, 0), siz(n + 1, 0), 
          dep(n + 1, 0), dfn(n + 1, 0), zSon(n + 1, 0),
          rnk(n + 1, 0),
          st(n, MOD) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs1(int x, int f, int h) {
        dep[x] = h;
        fa[x] = f;
        siz[x] = 1;
        for (auto &son : adj[x]) {
            if (son == f) continue;
            dfs1(son, x, h + 1);
            if (!zSon[x] || siz[son] > siz[zSon[x]]) {
                zSon[x] = son;
            }
            siz[x] += siz[son];
        }
    }

    void dfs2(int x, int t) {
        dfn[x] = cur++;
        rnk[dfn[x]] = x;
        top[x] = t;
        val[dfn[x]] = arr[x]; 
        
        if (!zSon[x]) return;
        dfs2(zSon[x], t);
        
        for (auto &son : adj[x]) {
            if (son != fa[x] && son != zSon[x]) {
                dfs2(son, son);
            }
        }
    }

    void init() {
        dfs1(root, 0, 1);
        dfs2(root, root);
        st.init(val); 
    }

    int lca(int x, int y) {
        while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]]) swap(x, y);
            x = fa[top[x]];
        }
        return dep[x] < dep[y] ? x : y;
    }

    int kth_root(int x, int k) {
        if (dep[x] <= k) return -1;
        while (k > 0) {
            int dist = dep[x] - dep[top[x]];
            if (k <= dist) {
                return rnk[dfn[x] - k];
            }
            k -= dist + 1;
            x = fa[top[x]];
        }
        return x;
    }

    void update_path(int x, int y, int add) {
        while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]]) swap(x, y);
            st.update(dfn[top[x]], dfn[x], add);
            x = fa[top[x]];
        }
        if (dep[x] > dep[y]) swap(x, y);
        st.update(dfn[x], dfn[y], add);
    }

    int query_path_sum(int x, int y) {
        int res = 0;
        while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]]) swap(x, y);
            res = (res + st.query_sum(dfn[top[x]], dfn[x])) % MOD;
            x = fa[top[x]];
        }
        if (dep[x] > dep[y]) swap(x, y);
        res = (res + st.query_sum(dfn[x], dfn[y])) % MOD;
        return res;
    }

    int query_path_max(int x, int y) {
        int res = -1e18;
        while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]]) swap(x, y);
            res = max(res, st.query_max(dfn[top[x]], dfn[x]));
            x = fa[top[x]];
        }
        if (dep[x] > dep[y]) swap(x, y);
        res = max(res, st.query_max(dfn[x], dfn[y]));
        return res;
    }

    void update_subtree(int x, int add) {
        st.update(dfn[x], dfn[x] + siz[x] - 1, add);
    }

    int query_subtree_sum(int x) {
        return st.query_sum(dfn[x], dfn[x] + siz[x] - 1);
    }

    int query_subtree_max1(int x) {
        return st.query_max(dfn[x], dfn[x] + siz[x] - 1);
    }
    int query_subtree_max2(int x) {
        int a = st.query_max(1, dfn[x] - 1);
        int b = st.query_max(dfn[x] + siz[x], n);
        return max(a, b);
    }
};

int sum;
int n, k;
// t = (t + val[son].first * C(n - cnt[son] - 1, k - (cnt[son] - 1)) % MOD) % MOD;
void dfs(int x, int fa, HLD &hld) {
    for (auto &son : hld.adj[x]) {
        int cnt = hld.siz[son]; // son 为根的子树的大小
        int mx = hld.query_subtree_max1(son); // son 为根的子树的最大值
        if (son == fa) {
            cnt = n - hld.siz[x];
            mx = hld.query_subtree_max2(x);
        }
        // cout << x << ' ' << son << ' ' << cnt << ' ' << mx << endl;
        if (cnt  - 1 <= k) {
            sum = (sum + mx * C(n - cnt - 1, k - (cnt - 1)) % MOD) % MOD;
        }
    }

    for (auto &son : hld.adj[x]) {
        if (son == fa) continue;
        dfs(son, x, hld);
    }
}
void solve() {
    sum = 0;
    cin >> n >> k;    
    HLD hld(n, 1, MOD);
    for (int i = 1; i <= n; i++) cin >> hld.arr[i];
    for (int i = 1; i < n; i++) {
        int u, v;cin >> u >> v;
        hld.add_edge(u, v);
    }
    hld.init();
    dfs(1, 0, hld);
    // cout << sum << endl;
    cout << sum * inv(C(n - 1, k)) % MOD << endl;
}

signed main() {
    int T; cin >> T;

    invv[1] = fac[0] = ifac[0] = 1;
    for (ll i = 2; i < N; ++i) invv[i] = (MOD - MOD / i) * invv[MOD % i] % MOD;
    for (ll i = 1; i < N; ++i) {
        fac[i] = fac[i-1] * i % MOD;
        ifac[i] = ifac[i-1] * invv[i] % MOD;
    }

    while (T--) solve();
}