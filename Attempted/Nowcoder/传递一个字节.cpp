#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define LNF 1e18
#define INF 0x3f3f3f3f
#define PII pair<int, int>

void fr() {
    int x;cin >> x;
    while (x) {
        cout << (x & 1);
        x >>= 1;
    }
}

void se() {
    string s;cin >> s;
    reverse(s.begin(), s.end());
    int res = 0;
    for (auto &c : s) {
        res = (res << 1) | (c - '0');
    }
    cout << res << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);cout.tie(nullptr);
    string op;cin >> op;
    if (op[0] == 'f') fr();
    else se();
}