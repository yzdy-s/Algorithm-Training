#include<bits/stdc++.h>
using namespace std;
#define int long long
int query(int a, int b) {
    cout << "? " << a << ' ' << b << endl;
    int ans;cin >> ans;
    return ans;
}

void solve() {
    int n;cin >> n;
    if(n==2)
    {
        if(query(1,2)==-2)
        {
            cout<<"over"<<endl;
        }
        else
        {
            query(1,2);
            cout<<"over"<<endl;
        }
        return;
    }
    stack<int>sc0,sc1;
    int a[]={query(1,2),query(1,3),0};
    if(a[0]==0)
    {
        if(a[1]==0)
        {
            a[2]=query(1,2);
            if(a[2]==2)
            {
                sc1.push(1);
                sc1.push(2);
                sc1.push(3);
            }
            else
            {
                sc0.push(1);
                sc0.push(2);
                sc0.push(3);
            }
            
        }
        else if(a[1]==2)
        {
            sc1.push(1);
            sc1.push(3);
            sc1.push(2);
        }
        else
        {
            sc0.push(1);
            sc0.push(3);
            sc0.push(2);
        }
        
    }
    else if(a[0]==2)
    {
        sc0.push(1);
        sc1.push(2);
        if(a[1]==0)
        {
            sc1.push(3);
        }
        else 
        {
            sc0.push(3);
        }
        
    }
    else
    {
        sc0.push(2);
        sc1.push(1);
        if(a[1]==0)
        {
            sc0.push(3);
        }
        else
        {
            sc1.push(3);
        }
        
    }
    for(int i=4;i<=n;i++)
    {
        if(sc1.size())
        {
            int x=sc1.top();sc1.pop();
            sc0.push(x);
            int b=query(x,i);
            if(b==0)
            {
                sc1.push(i);
            }
            else
            {
                sc0.push(i);
            }
            
        }
        else
        {
            int x=sc0.top();sc0.pop();
            sc1.push(x);
            int b=query(x,i);
            if(b==0)
            {
                sc0.push(i);
            }
            else
            {
                sc1.push(i);
            }
        }
        
    }
    if(sc1.size()==2)
    {
        int x=sc1.top();sc1.pop();
        int y=sc1.top();sc1.pop();
        query(x,y);
    }
    if (sc1.size() == 1) {
        cout << "!!!!! " << sc1.top() << '\n';
        // exit(-1);
    }
    cout<<"over"<<endl;
}
signed main() {
    int T;cin >> T;
    while (T--) solve();
}