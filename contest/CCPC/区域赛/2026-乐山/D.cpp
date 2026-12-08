#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;
    cin>>n;
    vector<int>a(n+1);
    int mx=0;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        mx=max(mx,a[i]);
    }
    if(mx%2==1)
    {
        for(int i=n;i>=1;i--)
        {
            if(a[i]==mx)
            {
                cout<<i<<'\n';return;
            }
        }
    }
    for(int i=1;i<=n;i++)
    {
        if(a[i]==mx)
        {
            cout<<i<<'\n';return;
        }
    }
}

signed main() {
    int T = 1; cin >> T;
    while (T--) solve();
}