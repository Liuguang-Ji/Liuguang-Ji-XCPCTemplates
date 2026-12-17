/*
Lucas定理解决组合数取模的问题
https://www.starrycoding.com/problem/125
对于取模数较小的时候需要用这个定理，避免阶乘为 0 导致 0 / 0
时间复杂度 O(p + logp) = O(p)
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
const int N = 2e5 + 10;
const int MOD = 998244853;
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
ll com(ll n, ll m, ll mod)
{
    if(n < m || m < 0)
        return 0;
    return f[n] * invf[m] % mod * invf[n - m] % mod;
}
ll lucas(ll n, ll m, ll p)
{
	if (m == 0)
		return 1;
	return lucas(n / p, m / p, p) * com(n % p, m % p, p) % p;
}
void solve()
{
    ll n, m, p;
    cin >> n >> m >> p;
    f[0] = 1;
    for(int i = 1; i < p; ++i)
        f[i] = f[i - 1] * i % p;
    invf[p - 1] = Inv(f[p - 1], p);
    for(int i = p - 1; i > 0; --i)
        invf[i - 1] = invf[i] * i % p;
    cout << lucas(n + m, min(n, m), p) << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while(_--)
        solve();
    return 0;
}