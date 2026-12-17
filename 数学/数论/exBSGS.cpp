//https://www.luogu.com.cn/problem/P4195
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

ll fpow(ll a, ll b, ll mod)
{
    ll ret = 1;
    while(b)
    {
        if(b & 1)
            ret = ret * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ret;
}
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
ll BSGS(ll a, ll b, ll mod)
{
    if(1 % mod == b % mod)
        return 0;
    ll k = ceil(sqrt(mod));
    unordered_map<ll, ll> mp;
    ll t = b % mod;
    for(int i = 0; i < k; ++i)
    {
        mp[t % mod] = i;
        t = a * t % mod;
    }
    ll s = fpow(a, k, mod);
    t = s;
    for(int i = 1; i <= k; ++i)
    {
        if(mp.find(t) != mp.end())
        {
            return i * k - mp[t];
            break;
        }
        t = t * s % mod;
    }
    return -1;
}
ll exBSGS(ll a, ll b, ll p)
{
    b = (b % p + p) % p;
    if(b % p == 1)
        return 0;
    if(__gcd(a, p) == 1)
        return BSGS(a, b, p);
    ll d = __gcd(a, p);
    if(b % d)
        return -1;
    ll ret = exBSGS(a, b / d * Inv(a / d, p / d), p / d);
    if(ret == -1)
        return -1;
    else
        return 1 + ret;
}
void solve()
{
    ll a, b, p;
    while(1)
    {
        cin >> a >> p >> b;
        if(a == 0 && b == 0 && p == 0)
            return;
        ll ret = exBSGS(a, b, p);
        if(ret == -1)
            cout << "No Solution\n";
        else
            cout << ret << '\n';
    } 
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
 //   cin >> _;
    while(_--)
        solve();
    return 0;
}