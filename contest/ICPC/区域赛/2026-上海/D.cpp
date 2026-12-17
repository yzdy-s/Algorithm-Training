#include<bits/stdc++.h>
using namespace std;
int main() {
    int T;cin >> T;
    while (T--) {
        int n;cin >> n;
        if (n == 3) {
            cout << "6 15 10" << endl;
            continue;
        }
        cout << "6 3 6 ";
        for (int i = 1; i <= n - 3; i++) cout << 2 << ' ';
        cout << endl;
    }
}