#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int a[7]={0};
    int mn=1e18;
    for(int i=1;i<=6;i++)
    {
        cin>>a[i];
        mn=min(mn,a[i]);
    }
    int ans=0;
    for(int i=mn;i>=0&&i>=mn-3;i--)
    {
        int mn2=1e18;
        for(int id=2;id<=6;id++)
        {
            mn2=min(mn2,a[id]-i);
        }
        for(int j=mn2;j>=0&&j>=mn2-3;j--)
        {
            int mn3=3;
            for(int id=2;id<=5;id++)
            {
                mn3=min(mn3,a[id]-i-j);
            }
            mn3=min(mn3,a[1]-i);

            for(int k=0;k<=mn3;k++)
            {
                int b[7];
                for(int id=2;id<=5;id++)
                {
                    b[id]=a[id]-i-j-k;
                }
                b[1]=a[1]-i-k;
                b[6]=a[6]-i-j;
                int x=0;
                x=i*1500+j*750+k*500;
                x+=b[1]/3*1000+b[1]%3*100;
                x+=b[2]/3*200;
                x+=b[3]/3*300;
                x+=b[4]/3*400;
                x+=b[5]/3*500+b[5]%3*50;
                x+=b[6]/3*600;
                ans=max(x,ans);
            }
        }
    }
    cout<<ans<<'\n';
}

signed main() {
    int T;cin >> T;
    while (T--) solve();
}