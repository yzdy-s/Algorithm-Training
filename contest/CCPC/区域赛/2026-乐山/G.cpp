#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAXN = 1e5 + 7;
const int MOD = 998244353;
const int MAXT = sqrt(MAXN) + 7;

vector<int> idx(MAXN), len(MAXN);
void build();

int calc();
int calct();
void solveqyf();


void solve() {
    int n, q;cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> idx[i];
    for (int i = 1; i <= n; i++) cin >> len[i];

    vector<vector<int>> dp(n + 1, vector<int>(2, 0));

    dp[1][0] = 1; // 向左
    dp[1][1] = 1; // 向右
    if (n >= 2 && len[1] > idx[2] - idx[1]) dp[1][1] = 0;
    for (int i = 2; i <= n; i++) {
        dp[i][1] = dp[i - 1][0] + dp[i - 1][1];
        dp[i][0] = dp[i - 1][0];
        if (len[i] + len[i - 1] <= idx[i] - idx[i - 1]) dp[i][0] += dp[i - 1][1];

        if (len[i] > idx[i] - idx[i - 1]) dp[i][0] = 0;
        if (i != n && len[i] > idx[i + 1] - idx[i]) dp[i][1] = 0;

        dp[i][0] %= MOD;
        dp[i][1] %= MOD;
    }

    cout << (dp[n][0] + dp[n][1]) % MOD << endl;
}

int n, q;
int tot;
vector<int> pos(MAXN + 7);
vector<int> st(MAXT + 7);
vector<int> ed(MAXT + 7);

void build () {
    int block = sqrt(n);
    tot = (n + block - 1) / block;

    for (int i = 1; i <= tot; i++) {
        st[i] = ed[i - 1] + 1;
        ed[i] = i * block;
    }
    ed[tot] = n;
    for (int i = 1; i <= n; i++) {
        pos[i] = (i - 1) / block + 1;
    }
}

/*
for (int i = 2; i <= n; i++) {
    dp[i][1] = dp[i - 1][0] + dp[i - 1][1];
    dp[i][0] = dp[i - 1][0];

    if (len[i] + len[i - 1] <= idx[i] - idx[i - 1]) dp[i][0] += dp[i - 1][1];
    if (len[i] > idx[i] - idx[i - 1]) dp[i][0] = 0;
    if (i != n && len[i] > idx[i + 1] - idx[i]) dp[i][1] = 0;

    dp[i][0] %= MOD;
    dp[i][1] %= MOD;
    }
*/
int dp[2][(int)2e5+10][2]; // {左端点朝向 - 前i个 - 朝向哪里}
int cjp()
{
    int ans=0;
    int a[2]={0},b[2]={0};
    a[0]=dp[0][1][0]+dp[1][1][0];
    a[1]=dp[0][1][1]+dp[1][1][1];
    for(int i=2;i<=tot;i++)
    {
        int l1=st[i-1],r1=ed[i-1],l2=st[i],r2=ed[i];
        if(idx[l2]-len[l2]>=idx[r1])
        {
            b[0]+=a[0];
        }
        if(idx[l2]-len[l2]>=idx[r1]+len[r1])
        {
            b[0]+=a[1];
        }

    }
}


int calc() {
    vector<array<int, 2>> ddp(tot + 1);
    ddp[0][0] = 1;
    ddp[0][1] = 0;
    idx[0] = -1e12;
    for (int b = 1; b <= tot; ++b) {
        int lid = st[b], rid = ed[b];
        for (int sr = 0; sr <= 1; ++sr) {
            if (len[lid] <= idx[lid] - idx[lid-1]) {
                ddp[b][sr] += ddp[b-1][0] * ((dp[0][rid][sr] + dp[1][rid][sr]) % MOD) % MOD;
                ddp[b][sr] %= MOD;
            }
            else {
                ddp[b][sr] += ddp[b-1][0] * dp[1][rid][sr] % MOD;
                ddp[b][sr] %= MOD;
            }

            if (len[lid] + len[lid-1] <= idx[lid] - idx[lid-1]) {
                ddp[b][sr] += ddp[b-1][1] * ((dp[0][rid][sr] + dp[1][rid][sr]) % MOD) % MOD;
                ddp[b][sr] %= MOD;
            }
            else {
                ddp[b][sr] += ddp[b-1][1] * dp[1][rid][sr] % MOD;
                ddp[b][sr] %= MOD;
            }
        }
    }
    return (ddp[tot][0] + ddp[tot][1]) % MOD;
}
void calct(int b) {
    // 块内
    dp[0][st[b]][0] = (st[b] == 1) || (len[st[b]] <= idx[st[b]] - idx[st[b]-1]);
    dp[0][st[b]][1] = 0;
    for (int i = st[b] + 1; i <= ed[b]; i++) {
        dp[0][i][1] = dp[0][i - 1][0] + dp[0][i - 1][1];
        dp[0][i][0] = dp[0][i - 1][0];

        if (len[i] + len[i - 1] <= idx[i] - idx[i - 1]) dp[0][i][0] += dp[0][i - 1][1];
        if (len[i] > idx[i] - idx[i - 1]) dp[0][i][0] = 0;
        if (i != n && len[i] > idx[i + 1] - idx[i]) dp[0][i][1] = 0;

        dp[0][i][0] %= MOD;
        dp[0][i][1] %= MOD;
    }

    dp[1][st[b]][1] = (st[b] == n) || (len[st[b]] <= idx[st[b]+1] - idx[st[b]]);
    dp[1][st[b]][0] = 0;
    for (int i = st[b] + 1; i <= ed[b]; i++) {
        dp[1][i][1] = dp[1][i - 1][0] + dp[1][i - 1][1];
        dp[1][i][0] = dp[1][i - 1][0];

        if (len[i] + len[i - 1] <= idx[i] - idx[i - 1]) dp[1][i][0] += dp[1][i - 1][1];
        if (len[i] > idx[i] - idx[i - 1]) dp[1][i][0] = 0;
        if (i != n && len[i] > idx[i + 1] - idx[i]) dp[1][i][1] = 0;

        dp[1][i][0] %= MOD;
        dp[1][i][1] %= MOD;
    }
}

void solveqyf() {
    cin >> n >> q;
    build();
    for (int i = 1; i <= n; i++) cin >> idx[i];
    for (int i = 1; i <= n; i++) cin >> len[i];
    // 第 t 块的 dp[0/1][ed[t]][0/1]
    
    for (int b = 1; b <= tot; b++) calct(b);

    // int val[2][tot + 1][2];
    // val[0][1][0] = dp[0][ed[1]][0];
    // val[0][1][1] = dp[0][ed[1]][1];
    // val[1][1][0] = dp[1][ed[1]][0];
    // val[1][1][1] = dp[1][ed[1]][1];
    // int s4[tot + 1];
    // s4[1] = val[0][1][0] + val[0][1][1] + val[1][1][0] + val[1][1][1];
    // // 1右   0左
    // for (int b = 2; b <= tot; b++) {
    //     val[1][b][0] = (dp[1][ed[b]][0] + s4[b - 1]) % MOD;
    //     val[1][b][1] = (dp[1][ed[b]][0] + s4[b - 1]) % MOD;

    //     val[0][b][0] = (dp[0][ed[b]][0] + val[0][ed[b - 1]][0] + val[1][ed[b - 1]][0]) % MOD;
    //     val[0][b][1] = (dp[0][ed[b]][1] + val[0][ed[b - 1]][0] + val[1][ed[b - 1]][0]) % MOD;
        
    //     if (len[ed[b - 1]] + len[st[b]] <= idx[st[b]] - idx[ed[b - 1]]) {
    //         val[0][b][0] = (dp[0][ed[b]][0] + val[0][ed[b - 1]][1] + val[1][ed[b - 1]][1]) % MOD;
    //         val[0][b][1] = (dp[0][ed[b]][1] + val[0][ed[b - 1]][1] + val[1][ed[b - 1]][1]) % MOD;
    //     }

    //     if () {

    //     }
    //     if () {
            
    //     }
    // }

    cout << calc() << '\n';
    while (q--) {
        int j, v; cin >> j >> v;
        len[j] = v;
        calct(pos[j]);
        cout << calc() << '\n';
    }
}


signed main() {
    int T = 1; //cin >> T;
    while (T--) solveqyf();
}