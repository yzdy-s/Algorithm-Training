#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;
    cin>>n;
    vector<int>a(n+2),v(n+1),sum(n+1);
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
    }
    a[0]=a[n];
    a[n+1]=a[1];
    for(int i=1;i<=n;i++)
    {
        v[i]=min(a[i],a[i+1]);
    }
    sort(v.begin()+1,v.end());
    int ans=0;
    for(int i=1;i<=n;i++)
    {
        sum[i]=sum[i-1]+v[i];
    }
    int id=1;
    for(int i=1;i<=n;i++)
    {
        int x=-min(a[i],a[i-1])-min(a[i],a[i+1]);
        int l=1,r=n,res=0;
        while(l<=r)
        {
            int mid=(l+r)/2;
            if(v[mid]<a[i])
            {
                res=mid;
                l=mid+1;
            }
            else
            {
                r=mid-1;
            }
            
        }
        x+=sum[res]+(n-res)*a[i];
        ans=max(x,ans);
        if(ans==x)
        {
            id=i;
        }
    }
    cout<<ans<<'\n';
    for(int i=1;i<=n-2;i++)
    {
        int j=id+i;
        int k=j+1;
        if(j>n)
        {
            j%=n;
        }
        if(k>n)
        {
            k%=n;
        }
        cout<<id<<' '<<j<<' '<<k<<'\n';
    }
    
}

signed main() {
    int T = 1; cin >> T;
    while (T--) solve();
}