#include <bits/stdc++.h>
using namespace std;
#define int long long
void solve() {
    int n,t[5]={0};
    cin>>n>>t[1]>>t[2]>>t[3];
    
    vector<pair<int,int>>v;
    v.push_back({t[1],1});
    v.push_back({t[2],2});
    v.push_back({t[3],3});
    map<int,int>mp;
    sort(v.begin(),v.end());
    for(int i=0;i<3;i++)
    {
        t[i+1]=v[i].first;
        mp[v[i].second]=i+1;
    }
    vector<int>a[4];
    int sum[4]={0},q[4]={0};
    for(int i=1;i<=n;i++)
    {
        int l,r;
        cin>>l>>r;
        a[mp[l]].push_back(r);
        sum[mp[l]]+=r;
    }
    int c;
    cin>>c;
    for(int i=1;i<=3;i++)
    {
        if(a[i].size())
        {
            sort(a[i].begin(),a[i].end());
        }
        sum[i]+=sum[i-1];
        if(sum[i]>t[i])
        {
            cout<<"NO\n";
            return;
        }

    }
    sum[1]=t[1]-sum[1];
    sum[2]=t[2]-sum[2];
    int ans=0,time=0;
    while(n--)
    {
        int f=0,x=1e18;
        if(q[1]<a[1].size())
        {
            x=a[1][q[1]];
            f=1;
        }
        if(q[2]<a[2].size())
        {
            int y=a[2][q[2]];
            if((q[1]>=a[1].size()||y<=sum[1])&&y<x)
            {
                x=y;
                f=2;
            }
        }
        if(q[3]<a[3].size())
        {
            int y=a[3][q[3]];
            if((q[1]>=a[1].size()||y<=sum[1])&&(q[2]>=a[2].size()||y<=sum[2])&&y<x)
            {
                x=y;
                f=3;
            }
        }
        q[f]++;
        if(f>=2)
        {
            sum[1]-=x;
            
        }
        if(f==3)
        {
            sum[2]-=x;
        }

        time+=x;
        ans+=time;
    }
    
    
    if(ans<c)
    {
        cout<<"YES\n";
    }
    else
    {
        cout<<"NO\n";
    }
    
}


signed main() {
    int T;cin >> T;
    while (T--) solve();
}