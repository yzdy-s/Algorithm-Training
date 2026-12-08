#include<bits/stdc++.h>
using namespace std;
#define int long long
string s;

int calc(int pos) {
    if (s[pos] == 'X') return 10;
    if (s[pos] == '/') return 10 - (s[pos - 1] - '0');
    return s[pos] - '0';
}

void solve() {
    int n;cin >> n;
    cin >> s;
    int pos = 0;
    for (int i = 1; i <= n; i++) {
        
        int res = 0; // 分数
        for (int j = 1; j <= 9; j++) {
            int t = res;
            if (s[pos] == 'X') {
                res += 10;
                res += calc(pos + 1);
                res += calc(pos + 2);
                pos += 1;
            } else if (s[pos + 1] == '/') {
                res += 10;
                res += calc(pos + 2);
                pos += 2;
            } else {
                res += calc(pos);
                res += calc(pos + 1);

                pos += 2;
            }
            // cout << res - t << endl;
        }

        // 第十轮
        if (s[pos] == 'X') { // 全中
            res += 10;
            res += calc(pos + 1);
            res += calc(pos + 2);

            pos += 3;
        } else {
            if (s[pos + 1] == '/') { // 补中
                res += 10;
                res += calc(pos + 2);

                pos += 3;
            } else {
                res += calc(pos);
                res += calc(pos + 1);

                pos += 2;
            }
        }
        cout << res << " \n"[i == n];
    }
}

signed main() {
    int T;cin >> T;
    while (T--) solve();
}