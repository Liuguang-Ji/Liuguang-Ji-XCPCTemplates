// https://www.luogu.com.cn/problem/P4720
#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll fpow(ll a, ll b, ll mod = MOD)
{
    ll ret = 1;
    while(b)
    {
        if(b & 1)
            ret = ret * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ret % mod;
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
ll Inv(ll a, ll mod = MOD)
{
    ll x, y;
    ll d = exgcd(a, mod, x, y);
    if(d > 1)
        return 0;
    return (x % mod + mod) % mod;
}
vector<pll> getfac(ll p)
{
    vector<pll> ret;
    for(ll i = 2; i * i <= p; ++i)
    {
        if(p % i)
            continue;
        ll cnt = 0;
        while(p % i == 0)
            cnt++, p /= i;
        ret.push_back({i, cnt});
    }
    if(p > 1)
        ret.push_back({p, 1});
    return ret;
}
ll exCRT(vector<ll> & a, vector<ll> & b)// a 是模数，b 是值
{
    int n = (int)a.size() - 1;
    ll ret = 0, M = 1;
    for(int i = 1; i <= n; ++i)
    {
        ll c = b[i] - ret;
        ll x, y;
        ll d = exgcd(M, a[i], x, y);
        if(abs(b[i] - ret) % d)
            return -1;
        c = (c % a[i] + a[i]) % a[i];
        x = x * (c / d) % (a[i] / d);
        x = (x % (a[i] / d) + (a[i] / d)) % (a[i] / d);
        ll tmp = M * (a[i] / d);
        ret = (ret + M * x % tmp) % tmp;
        M = tmp;
    }
    return ret;
}
ll getf(ll n, ll p, ll pk, const vector<ll> & pre)// 瓶颈：O(p^k + log^2n)
{
    if(n == 0)
        return 1;
    ll ret = getf(n / p, p, pk, pre);
    ret = ret * fpow(pre[pk], n / pk, pk) % pk;
    ll u = n / pk * pk;
    ret = ret * pre[n - u] % pk;
    return ret;
}
ll getg(ll n, ll p)
{
    if(n == 0)
        return 0;
    return (n / p) + getg(n / p, p);
}
ll exlucas(ll n, ll m, ll p)
{
    if(m > n || m < 0)
        return 0;
    vector<pll> c = getfac(p);
    vector<ll> a{0}, b{0};
    for(const auto & [p, k] : c)
    {
        ll pk = 1;
        for(int i = 1; i <= k; ++i)
            pk = pk * p;
        vector<ll> pre(pk + 1, 1);
        for(int i = 1; i <= pk; ++i)
            pre[i] = pre[i - 1] * (i % p ? i : 1) % pk;
        ll w = getg(n, p) - getg(m, p) - getg(n - m, p);
        ll cur = getf(n, p, pk, pre) * Inv(getf(m, p, pk, pre), pk) % pk * Inv(getf(n - m, p, pk, pre), pk) % pk * fpow(p, w, pk) % pk;
        a.push_back(pk);
        b.push_back(cur);
    }
    return exCRT(a, b);
}

void solve()
{
    ll n, m, p;
    cin >> n >> m >> p;
    cout << exlucas(n, m, p) << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    int _ = 1;
   // cin >> _;
    while(_--)
        solve();
    return 0;
}