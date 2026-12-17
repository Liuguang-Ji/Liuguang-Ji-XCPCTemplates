//https://www.luogu.com.cn/problem/P4781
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
ll get_fk(ll k, vector<pll>& point, ll mod = MOD)
{
    ll n = point.size();
    ll ret = 0;
    for(int i = 0; i < n; ++i)
    {
        auto [x, y] = point[i];
        ll cnt1 = y, cnt2 = 1;
        for(int j = 0; j < n; ++j)
        {
            if(i == j)
                continue;
            auto [u, v] = point[j];
            cnt1 = cnt1 * ((k - u + mod) % mod) % mod;
            cnt2 = cnt2 * ((x - u + mod) % mod) % mod;
        }
        ret = (ret + cnt1 * Inv(cnt2, mod) % mod) % mod;
    }
    return ret;
}
void solve()
{
    vector<pll> point;
    ll n, k;
    cin >> n >> k;
    for(int i = 1; i <= n; ++i)
    {
        ll x, y;
        cin >> x >> y;
        point.push_back({x, y});
    }
    ll ans = get_fk(k, point);
    cout << ans << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
   // cin >> _;
    while(_--)
        solve();
    return 0;
}