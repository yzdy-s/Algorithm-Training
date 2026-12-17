#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define LNF 1e18
#define INF 0x3f3f3f3f
#define PII pair<int, int>


const int MAXN = 3e5 + 7;

const int MOD = 998244353;
vector<int> f(MAXN + 7);
vector<int> finv(MAXN + 7);

int ksm(int a, int b) {
    int res = 1;
    a %= MOD;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

void init() {
    f[0] = finv[0] = 1;
    f[0] = 1;
    for (int i = 1; i <= MAXN; i++) f[i] = f[i-1] * i % MOD;
    finv[MAXN] = ksm(f[MAXN], MOD - 2);
    for (int i = MAXN - 1; i >= 0; i--) finv[i] = finv[i+1] * (i+1) % MOD;
}

int C(int n, int m) {
    return f[n] * finv[m] % MOD * finv[n-m] % MOD;
}

int A(int n, int m) {
    return f[n] % MOD * finv[n-m] % MOD;
}

void solve(){
    int n;cin >> n;
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) cin >> arr[i];
    sort(arr.begin() + 1, arr.end());
    int res = 0;
    for (int i = 1; i <= n; i++) {
        int j = i;
        while (j <= n && arr[j] == arr[i]) j++;
        int y = j - i;
        int x = n - y;

        // cout << y << ' ' << x << endl;
        // cout << "-------" << endl;
        int t = 0;
        for (int k = 1; k <= min(x + 1, y); k++) {
            t = (t + C(x + 1, k) * C(y,k-1)) % MOD;
            // cout << t << ' ' << C(x + 1, k) << endl;
        }
        res = (res + t * A(x, x) % MOD * A(y, y) % MOD) % MOD;

        i = j - 1;
    }

    cout << res << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    init();
    int T = 1;cin >> T;
    while (T--) solve();
}