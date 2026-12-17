#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e5 + 10;
const ll MOD = 200003;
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
    return ret;
}
ll Inv(ll x, ll mod = MOD)
{
    return fpow(x, mod - 2, mod);
}
unordered_map<ll, ll> mp;
ll g = 2, up;

ll BSGS(ll b, ll mod)//a > 0
{
    if(1 % mod == b % mod)
        return 0;
    ll k = up;
    ll s = fpow(g, k, mod);
    ll t = s * Inv(b, mod) % MOD;
    for(int i = 1; i <= (mod + k - 1) / k; ++i)
    {
        if(mp.find(t) != mp.end())
            return i * k - mp[t];
        t = t * s % mod;
    }
    return -1;
}
void Init(ll n)
{
    up = sqrtl(n * MOD) + 1;
    ll t = 1;
    for(int i = 0; i < up; ++i)
    {
        mp[t % MOD] = i;
        t = t * g % MOD;
    }
}
void solve()
{
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    int _ = 1;
  //  cin >> _;
    while(_--)
        solve();
    return 0;
}