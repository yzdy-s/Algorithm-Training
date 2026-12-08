#include<bits/stdc++.h>
using namespace std;
#define int long long
#define PII pair<int, int>
int n, A, B, C;
bool calc(int x, int h) {
    if (C <= x && x <= A) return h <= B;
    return C * h <= B * x;
}
void solve() {
    cin >> n >> A >> B >> C;
    vector<PII> arr(n + 1); // h - w
    for (int i = 1; i <= n; i++) {
        int a, b;cin >> a >> b;
        arr[i] = {b, a};
    }
    sort(arr.begin() + 1, arr.end(), greater<PII>());
    priority_queue<int> pq;
    int cur = 0, h = 1e18;
    for (int i = 1; i <= n; i++) {
        // cout << arr[i].first << ' ' << arr[i].second << endl;
        cur += arr[i].second;
        h = arr[i].first;
        pq.push(arr[i].second);
        if (!calc(A - cur, h)) {
            cur -= pq.top();
            pq.pop();
        }
        // cout << pq.size() << endl;
    }

    cout << pq.size() << endl;
}

signed main() {
    int T = 1;//cin >> T;
    while (T--) solve();
}