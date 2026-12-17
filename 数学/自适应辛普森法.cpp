// LG P4525 【模板】自适应辛普森法 1 https://www.luogu.com.cn/problem/P4525
// LG P4526 【模板】自适应辛普森法 2 https://www.luogu.com.cn/problem/P4526
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

double a;

double f(double x)
{
    return pow(x, a / x - x);
}
double simpson(double l, double r)
{
    double mid = (l + r) / 2;
    return (f(l) + f(r) + 4 * f(mid)) * (r - l) / 6;
}
double query(double l, double r, double eps, double A)
{
    double mid = l + (r - l) / 2;
    double t1 = simpson(l, mid), t2 = simpson(mid, r);
    if (fabs(t1 + t2 - A) <= eps * 15)
        return t1 + t2 + (t1 + t2 - A) / 15;
    else
        return query(l, mid, eps / 2, t1) + query(mid, r, eps / 2, t2);
}
void solve()
{
    cin >> a;
    if(a < 0)
        cout << "orz\n";
    else
        cout << query(1e-9, 15, 1e-7, simpson(1e-9, 15)) << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(5);
    int _ = 1;
  //  cin >> _;
    while (_--)
        solve();
    return 0;
}