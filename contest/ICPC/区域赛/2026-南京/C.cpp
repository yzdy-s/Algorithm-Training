#include<bits/stdc++.h>
using namespace std;
#define int long long
#define PII pair<int, int>
int n, m, k;
int cjp(int cnt_a,int height_a,int cnt_b,int height_b)
{
    if(cnt_a > cnt_b)
    {
        swap(cnt_a, cnt_b);
        swap(height_a , height_b);
    }
    if(cnt_a == cnt_b)
    {
        return 0;
    }
    else
    {
        return cnt_b - cnt_a;
    }
    
}
void solve() {
    cin >> n >> m >> k;
    map<PII, PII> mp; // {x, y} - {h, cnt}

    int f = 1;
    for (int i = 1; i <= k; i++) {
        int x, y, h;cin >> x >> y >> h;
        if ((x == 1 && y == 1) || (x == 1 && y == m) || (x == n && y == 1) || (x == n && y == m)) {
            mp[{x, y}].first += h;
            mp[{x, y}].second++;
        } else {
            f = 0;
        }
    }
    if(!f)
    {
        cout<<-1<<'\n';
        return;
    }
    int ans=cjp(mp[{1, 1}].second,mp[{1, 1}].first,mp[{n, m}].second,mp[{n, m}].first);
    if(n!=1&&m!=1)
    ans+=cjp(mp[{1, m}].second,mp[{1, m}].first,mp[{n, 1}].second,mp[{n, 1}].first);
    cout << ans << endl;
}

signed main() {
    int T;cin >> T;
    while (T--) solve();
}