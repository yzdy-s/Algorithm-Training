#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;


constexpr int N = 200005;
const ld PI = acos(-1);
const ld EPS = 1e-12;

struct Point {
    ld x, y;
    Point(ld x = 0, ld y = 0) : x(x), y(y) {}
} o, p[N];

Point rotate(Point a, ld b) {
    return Point(a.x * cos(b) - a.y * sin(b), a.x * sin(b) + a.y * cos(b));
}
Point operator+(Point a, Point b) { return Point(a.x + b.x, a.y + b.y); }
Point operator-(Point a, Point b) { return Point(a.x - b.x, a.y - b.y); }
Point operator*(Point a, ld t) { return Point(a.x * t, a.y * t); }
Point operator*(ld t, Point a) { return Point(t * a.x, t * a.y); }
Point operator/(Point a, ld t) { return Point(a.x / t, a.y / t); }

// cross
ld operator*(Point a, Point b) { return a.x * b.y - a.y * b.x; }

Point getNode(Point a, Point u, Point b, Point v) {
    ld t = (a - b) * v / (v * u);
    return a + u * t;
}

bool equal(ld a, ld b) {
    return fabs(a - b) < EPS;
}

ll len2(Point a) {
    return a.x * a.x + a.y * a.y;
}

void solve() {
    ll n; cin >> n;
    for (int i = 1; i <= n; ++i) cin >> p[i].x >> p[i].y;
    p[0] = p[n];
    vector<pair<ld, int>> vp; vp.reserve(n * 3);

    for (int i = 1; i <= n; ++i) {
        Point A = p[i-1], B = p[i];
        Point H = getNode(o, rotate(B - A, PI / 2), B, B - A);
        ll r1 = len2(A), r2 = len2(B);
        if (fabs((A - H) * (B - H)) < EPS) {
            if (r1 > r2) swap(r1, r2);
            vp.emplace_back(r1, 11);
            vp.emplace_back(r2, 10);
        } else {
            vp.emplace_back(len2(H), 12);
            if (r1 == r2) {
                vp.emplace_back(r1, 20);
            }
            else {
                vp.emplace_back(r1, 21);
                vp.emplace_back(r2, 10);
            }
        }
    }

    sort(vp.begin(), vp.end());

    ll res = 0, cnt = 0, del = 0;
    ld la = -1;
    for (auto [val, st] : vp) {
        if (!equal(val, la)) cnt -= del;
        cnt += st / 10;
        del += st / 10 - st % 10;
        res = max(res, cnt);
        la = st;
        cout << val << ' ' << st << ' ' << cnt << '\n';
    }
    cout << res << '\n';
}

signed main() {
    int T; cin >> T;
    while (T--) solve();
}