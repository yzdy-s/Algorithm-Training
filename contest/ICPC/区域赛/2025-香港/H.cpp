#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;cin >> T;
    while (T--) {
        string s;cin >> s;
        int f = 2;
        for (int i = 0; i < s.size() - 1; i++) {
            if (s[i] == s[i + 1]) f = 1;
        }
        cout << s.size() - f << endl;
    }
}