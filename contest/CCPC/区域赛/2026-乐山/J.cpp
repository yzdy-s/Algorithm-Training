#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e5+100;
int f[N];
int n;
int a[N];
int check(int m)
{
    int x=m,y=1,z=0;
    int id=2;
    for(int i=1;i<=m;i++)
    {
        z+=x/y;
        if(id>n)
        {
            return 1;
        }
        if(a[id]<i)return 0;
        if(z>n)
        {
            return 1;
        }
        x*=m-i;
        y*=i+1;
        int b=gcd(x,y);
        x/=b;
        y/=b;
        while(z)
        {
            if(id>n)
            {
                return 1;
            }
            if(a[id]>=i)
            {
                id++;
                z--;
            }
            else 
            {
                return 0;
            }
            
        }
    }
    if(id<=n) return 0;
    return 1;
}
void solve() {
    
    cin>>n;
    int cnt0=0;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        if(a[i]==0)cnt0++;
    }
    if(cnt0>1)
    {
        cout<<-1<<'\n';
        return;
    }
    sort(a+1,a+1+n);
    int l=0,r=n,ans=n;
    while(l<=r)
    {
        int mid=(l+r)/2;
        if(check(mid))
        {
            ans=mid;
            r=mid-1;
        }
        else
        {
            l=mid+1;
        }
        
    }
    cout<<ans<<'\n';
}

signed main() {
    int T = 1; cin >> T;
    while (T--) solve();
}