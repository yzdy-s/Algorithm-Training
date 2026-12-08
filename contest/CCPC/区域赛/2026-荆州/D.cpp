#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;
    cin>>n;
    map<int,int>mp;
    int f=1;
    vector<pair<int,int>>v(n+1);
    for(int i=1;i<=n;i++)
    {
        cin>>v[i].second>>v[i].first;
        
    }
    sort(v.begin()+1,v.end());
    for(int i=1;i<n;i++)
    {
        if(v[n].first%v[i].first)
        {
            f=0;
        }
        if(abs(v[n].second-v[i].second)%v[i].first)
        {
            f=0;
        }
    }

    if(f)
    {
        cout<<"YES\n";
    }
    else
    {
        cout<<"NO\n";
    }
    
}

signed main() {
    int T = 1; cin >> T;
    while (T--) solve();
}