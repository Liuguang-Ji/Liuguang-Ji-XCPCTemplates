//https://www.luogu.com.cn/problem/P3846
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
ll BSGS(ll a, ll b, ll mod)//a^ret = b  a > 0
{
    if(1 % mod == b % mod)
        return 0;
    ll k = ceil(sqrt(mod));
    unordered_map<ll, ll> mp;
    ll t = b % mod;
    for(int i = 0; i < k; ++i)
    {
        mp[t % mod] = i;
        t = t * a % mod;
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
void solve()
{
    ll a, b, p;
    cin >> p >> a >> b;
    ll ret = BSGS(a, b, p);
    if(ret == -1)
        cout << "no solution\n";
    else
        cout << ret << '\n';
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