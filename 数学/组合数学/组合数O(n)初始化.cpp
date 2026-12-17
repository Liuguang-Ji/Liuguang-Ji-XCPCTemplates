#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 4e7 + 10;
const ll MOD = 1e9 + 7;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll f[N], invf[N];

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
ll Inv(ll x, ll mod)
{
    return fpow(x, mod - 2, mod);
}
ll com(ll n, ll m)
{
    if(n < m || m < 0)
        return 0;
    return f[n] * invf[m] % MOD * invf[n - m] % MOD;
}
void Init()
{
    int n = 2e5;
    f[0] = 1;
    for(int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i % MOD;
    invf[n] = Inv(f[n], MOD);
    for(int i = n; i > 0; --i)
        invf[i - 1] = invf[i] * i % MOD;
}