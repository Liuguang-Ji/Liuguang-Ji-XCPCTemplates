// https://loj.ac/p/165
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
ll Inv(ll x, ll mod = MOD)
{
    return fpow(x, mod - 2, mod);
}
struct LagrangeApproximation
{
    vector<pll> point;
    vector<ll> w;
    ll idx = -1;

    void insert(ll x, ll y)
    {
        ll ret = 1;
        for(int i = 0; i <= idx; ++i)
        {
            w[i] = w[i] * ((point[i].first - x + MOD) % MOD) % MOD;
            ret = ret * ((x - point[i].first + MOD) % MOD) % MOD;
        }
        point.push_back({x, y});
        w.push_back(ret);
        idx++;
    }
    ll query(ll k)
    {
        for(int i = 0; i <= idx; ++i)
            if(k == point[i].first)
                return point[i].second;
        ll ret = 1, res = 0;
        for(int i = 0; i <= idx; ++i)
        {
            ret = ret * ((k - point[i].first + MOD) % MOD) % MOD;
            res = (res + point[i].second * Inv((k - point[i].first + MOD) % MOD * w[i] % MOD) % MOD) % MOD;
        }
        return ret * res % MOD;
    }
};
void Init()
{
    
}
void solve()
{
    ll q;
    cin >> q;
    LagrangeApproximation LA;
    while(q--)
    {
        ll op;
        cin >> op;
        if(op == 1)
        {
            ll x, y;
            cin >> x >> y;
            LA.insert(x, y);
        }
        else
        {
            ll k;
            cin >> k;
            cout << LA.query(k) << '\n';
        }
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    Init();
    int _ = 1;
  //  cin >> _;
    while(_--)
        solve();
    return 0;
}