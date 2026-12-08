#include<bits/stdc++.h>
using namespace std;
#define int long long

typedef long long ll;
constexpr int N = 200015;

ll f[N];
ll X, B, D;
void calc() {
    for (int i = 1; i <= B; ++i) f[i] = 0;
    for (int x = B+1; x <= X; ++x) {
        f[x] = 0x7fff'ffff'ffff'ffff;
        for (int d = 0; d <= D; ++d) {
            if ((x - d) % 2 == 0) {
                f[x] = min(f[x], f[(x-d)/2] + f[(x+d)/2] + 1);
            }
        }
    }

    map<int, int> cnt;
    for (int i = 1; i <= X; ++i) {
        // cout << i << ' ' << f[i] << '\n';
        ++cnt[f[i]];
    }

    // cout << "TIMES:\n";
    // for (auto [val, c] : cnt) {
    //     // cout << val << ' ' << c << '\n';
    //     if (__builtin_popcount(val + 1) == 1) cout << val << ' ' << c << '\n';
    // }

    cout << "real = " << f[X] << '\n';
}


void solve() {
    cin >> X >> B >> D;
    if (B <= D) return cout << (X - 1) / B << '\n', void();

    if (X <= B) return cout << "0\n", void();

    ll dp = 1, c = B, p = 2 * B, lenp1 = 2;
    while (1) {
        dp = lenp1 - 1;
        if (X <= p) break;
        if (X <= p + (lenp1 - 1) * D) {
            dp += (X - p + D - 1) / D;
            break;
        }
        c = c * 2LL - D;
        p += (lenp1 - 1) * D + c;
        lenp1 *= 2LL;
    }
    cout << dp << '\n';

    // calc(); ////
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    int T_ = 1; cin >> T_;
    while (T_--) solve();
    return 0;
}