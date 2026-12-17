#include<bits/stdc++.h>
using namespace std;
#define int long long

typedef long long ll;
ll st = 2;
int getans(int a, int b) {
    int rt = 0;
    if (st >> (a-1) & 1) --rt;
    else ++rt;
    
    if (st >> (b-1) & 1) --rt;
    else ++rt;

    st ^= 1 << (a-1);
    st ^= 1 << (b-1);
    return rt;
}

int query(int a, int b) {
    // cout << "? " << a << ' ' << b << endl;
    // int ans; cin >> ans;

    int ans = getans(a, b);
    return ans;
}

void myout(ll x) {
    string s;
    do {
        s += (char) ('0' + x % 2);
        x >>= 1;
    } while (x);
    reverse(s.begin(), s.end());
    cout << s << '\n';
}


void solve() {
    int n = __lg(st) + 1;

    if(n==2)
    {
        if(query(1,2)==-2)
        {
            // cout<<"over"<<endl;
        }
        else
        {
            query(1,2);
            // cout<<"over"<<endl;
        }
        if (st) {
            cout << "DAME!\n";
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
        myout(st);
        exit(-1);
    }
    // cout<<"over"<<endl;
    if (st) {
        cout << "DAME!\n";
    }
}


signed main() {

    for (int i = 3; i < (1 << 25); ++i) {
        if (__builtin_popcount(i) & 1) continue;
        st = i;
        solve();
    }
    cout << "DONE OK\n";
}
