#include<bits/stdc++.h>
using namespace std;
#define int long long
map<int, int> mn;
bool isW(int x) {
    int r = (int) sqrt(x);
    while (r * r < x) ++r;
    while (r * r > x) --r;
    return r * r == x;
}
void solve() {
    int a,b;
    cin>>a>>b;
    if(b>100)
    {
        int l=1,r=1e9;
        while(l<=r)
        {
            int mid=l+(r-l)/2;
            mid*=2;
            int x=mid*mid/2;
            if(x+1<=b&&x-1>=a)
            {
                cout<<x-1<<' '<<x+1<<'\n';
                return;
            }
            mid/=2;
            if(x-1<a)
            {
                l=mid+1;
            }
            else
            {
                r=mid-1;
            }
            
        }
        cout<<-1<<'\n';
    } else {
        for (int i = a; i <= b; i++) {
            if (mn[i] <= b) {
                cout << i << ' ' << mn[i] << endl;
                return;
            }
        }
        cout << -1 << endl;
    }
}
signed main() {
    int T = 1;cin >> T;
    for (int x = 1; x <= 100; x++) {
        mn[x] = 1e18;
        for (int y = x + 1; y <= 100; y++) {
            if (isW(x + y) && isW(x * y + 1)) {
                mn[x] = y;
                break;
            }
        }
    }
    while (T--) solve();
}