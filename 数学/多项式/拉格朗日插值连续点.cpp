//https://codeforces.com/contest/622/problem/F 计算 \sum_{i = 1}^n i^k
#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e6 + 10;
const ll MOD = 1e9 + 7;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll f[N], invf[N];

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
void Init()// O(n)预处理阶乘
{
    int n = 2e6;
    f[0] = 1;
    for(int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i % MOD;
    invf[n] = Inv(f[n], MOD);
    for(int i = n; i > 0; --i)
        invf[i - 1] = invf[i] * i % MOD;
}
ll get_fk(ll k, vector<ll>& point, ll st = 0, ll mod = MOD)//连续取点O(n)，1base，起点 = st + 1
{
    ll n = point.size() - 1;
    ll ret = 0;
    vector<ll> pre(n + 1, 1), suf(n + 2, 1);
    for(int i = 1; i <= n; ++i)
        pre[i] = pre[i - 1] * (k - i - st) % mod;
    for(int i = n; i >= 1; --i)
        suf[i] = suf[i + 1] * (k - i - st) % mod;
    for(int i = 1; i <= n; ++i)
    {
        ll p = pre[i - 1] * suf[i + 1] % mod;
        ll q = invf[i - 1] * invf[n - i] % mod;
        ret = (ret + point[i] * p % mod * q % mod * ((n - i) % 2 ? -1 : 1) + mod) % mod;
    }
    return ret;
}
void solve()
{
    ll n, k;
    cin >> n >> k;
    vector<ll> point{0};
    ll cnt = 0;
    for(int i = 1; i <= k + 2; ++i)
    {
        cnt = (cnt + fpow(i, k)) % MOD;
        point.push_back(cnt);
    }
    ll ans = get_fk(n, point);
    cout << ans << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    Init();
    int _ = 1;
   // cin >> _;
    while(_--)
        solve();
    return 0;
}