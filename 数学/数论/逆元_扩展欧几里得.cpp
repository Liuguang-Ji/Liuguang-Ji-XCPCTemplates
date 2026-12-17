//可以解决非素数模数的逆元，但要求互质
//模板 [NOIP 2012 提高组] 同余方程
//https://www.luogu.com.cn/problem/P1082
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

ll exgcd(ll a, ll b, ll &x, ll &y)
{
    if(b == 0)
    {
        x = 1, y = 0;
        return a;
    }
    ll d = exgcd(b, a % b, y, x);
    y -= x * (a / b);
    return d;
}
ll Inv(ll a, ll mod)
{
    ll x, y;
    ll d = exgcd(a, mod, x, y);
    if(d > 1)
        return 0;
    return (x % mod + mod) % mod;
}
void solve()
{
    ll a, b;
    cin >> a >> b;
    cout << Inv(a, b) << '\n';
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