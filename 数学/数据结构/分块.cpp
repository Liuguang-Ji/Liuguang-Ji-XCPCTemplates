// https://www.luogu.com.cn/problem/P3372
#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 5e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll a[N], bl[N], mdf[N];
ll len;

void modify(ll l, ll r, ll x)
{
    ll u = (l - 1) / len;
    ll v = (r - 1) / len;
    if(u == v)
    {
        for(int i = l; i <= r; ++i)
            a[i] += x;
        bl[u] += (r - l + 1) * x;
        return;
    }
    for(int i = l; i <= (u + 1) * len; ++i)
        a[i] += x;
    for(int i = u + 1; i < v; ++i)
        bl[i] += len * x, mdf[i] += x;
    for(int i = v * len + 1; i <= r; ++i)
        a[i] += x;
    bl[u] += ((u + 1) * len - l + 1) * x;
    bl[v] += (r - v * len) * x;
}
ll query(ll l, ll r)
{
    ll ans = 0;
    ll u = (l - 1) / len;
    ll v = (r - 1) / len;
    if(u == v)
    {
        for(int i = l; i <= r; ++i)
            ans += a[i] + mdf[u];
        return ans;
    }
    for(int i = l; i <= (u + 1) * len; ++i)
        ans += a[i] + mdf[u];
    for(int i = u + 1; i < v; ++i)
        ans += bl[i];
    for(int i = v * len + 1; i <= r; ++i)
        ans += a[i] + mdf[v];
    return ans;
}
void solve()
{
    ll n, q;
    cin >> n >> q;
    len = sqrtl(n);
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    for(int i = 1; i <= n; ++i)
        bl[(i - 1) / len] += a[i];
    while(q--)
    {
        ll op;
        cin >> op;
        if(op == 1)
        {
            ll l, r, x;
            cin >> l >> r >> x;
            modify(l, r, x);
        }
        else
        {
            ll l, r;
            cin >> l >> r;
            cout << query(l, r) << '\n';
        }
    }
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