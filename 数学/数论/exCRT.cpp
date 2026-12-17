// https://www.luogu.com.cn/problem/P1495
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

ll exgcd(ll a, ll b, lll &x, lll &y)
{
    if(!b)
    {
        x = 1, y = 0;
        return a;
    }
    ll d = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return d;
}
//lll abs(lll x) { return x >= 0 ? x : -x; }
lll exCRT(vector<ll> & a, vector<ll> & b)// a 是模数，b 是值
{
    int n = (int)a.size() - 1;
    lll ret = 0, M = 1;
    for(int i = 1; i <= n; ++i)
    {
        lll c = b[i] - ret;
        lll x, y;
        lll d = exgcd(M, a[i], x, y);
        if(abs(b[i] - ret) % d)
            return -1;
        c = (c % a[i] + a[i]) % a[i];
        x = x * (c / d) % (a[i] / d);
        x = (x % (a[i] / d) + (a[i] / d)) % (a[i] / d);
        lll tmp = M * (a[i] / d);
        ret = (ret + M * x % tmp) % tmp;
        M = tmp;
    }
    return ret;
}
void solve()
{
    ll n;
    cin >> n;
    vector<ll> a(n + 1), b(n + 1);
    for(int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    ll ans = exCRT(a, b);
    cout << ans << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    //cin >> _;
    while(_--)
        solve();
    return 0;
}