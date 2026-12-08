/* 

1
4
1 2 3
2 3 1
3 1 2
4 4 4





*/



#include<bits/stdc++.h>
using namespace std;

inline string query(int a, int b, int c) {
    cout << '?' << ' ' << a << ' ' << b << ' ' << c << endl;
    string rt; cin >> rt;
    return rt;
}
inline void guess(int a, int b, int c) {
    cout << '!' << ' ' << a << ' ' << b << ' ' << c << endl;
}

using pii = pair<int, int>;
constexpr int N = 1000006;
pii vp[N];
int idxb[N], idxc[N];

void solve() {
    int n; cin >> n;
    for (int _ = 1; _ <= n; ++_) {
        int aa;
        cin >> aa >> vp[aa].first >> vp[aa].second;
        idxb[vp[aa].first] = idxc[vp[aa].second] = aa;
    }

    vector<int> rem(n); // id = a
    iota(rem.begin(), rem.end(), 1);
    
    while (rem.size() > 1) {
        int mida = rem.size() / 2;
        vector<int> vb, vc;
        vb.reserve(rem.size());
        vc.reserve(rem.size());

        for (int i = 0;    i < mida;             ++i) vb.emplace_back(vp[rem[i]].first);
        for (int i = mida; i < (int) rem.size(); ++i) vc.emplace_back(vp[rem[i]].second);

        int lenb = vb.size();
        int lenc = vc.size();
        int midb = lenb / 2;
        int midc = lenc / 2;
        sort(vb.begin(), vb.end());
        sort(vc.begin(), vc.end());

        string res = query(rem[mida], vb[midb], vc[midc]);
        
        vector<int> nrem; nrem.reserve(rem.size());
        if (res[0] == '1') { // < ma
            if (res[1] == '1') { // < mb
                for (int i = 0; i < midb; ++i) nrem.emplace_back(idxb[vb[i]]);
            }
            else { // >= mb
                for (int i = midb; i < lenb; ++i) nrem.emplace_back(idxb[vb[i]]);
            }
        }
        else { // >= ma
            if (res[2] == '1') { // < mc
                for (int i = 0; i < midc; ++i) nrem.emplace_back(idxc[vc[i]]);
            }
            else { // >= mc
                for (int i = midc; i < lenc; ++i) nrem.emplace_back(idxc[vc[i]]);
            }
        }

        sort(nrem.begin(), nrem.end());
        rem.swap(nrem);
    }
    guess(rem[0], vp[rem[0]].first, vp[rem[0]].second);
}

signed main() {
    int T = 1; cin >> T;
    while (T--) solve();
}