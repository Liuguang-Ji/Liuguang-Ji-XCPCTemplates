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

ll fmul(ll a, ll b, ll mod)
{
    ll ret = 0;
    while(b)
    {
        if(b & 1)
            ret = (ret + a) % mod;
        a = (a + a) % mod;
        b >>= 1;
    }
    return ret;
}
ll fpow(ll a, ll b, ll mod)
{
    ll ret = 1;
    while(b)
    {
        if(b & 1)
            ret = fmul(a, ret, mod) % mod;
        a = fmul(a, a, mod) % mod;
        b >>= 1;
    }
    return ret;
}

void solve()
{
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