//https://www.luogu.com.cn/problem/P6091
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e6 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

bitset<N> vis, visexp;
vector<ll> pf;
vector<int> pr;
ll phi[N], minp[N];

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
void EulerSieve(ll n)
{
	pr.clear();
	vis.reset();
	vis[0] = vis[1] = 1, phi[1] = minp[1] = 1;
	for (ll i = 2; i <= n; ++i)
	{
		if (!vis[i])
        {
            pr.push_back(i);
            phi[i] = i - 1;
            minp[i] = i;
        }
		for (ll j = 0; j < pr.size() && i * pr[j] <= n; ++j)
		{
			vis[i * pr[j]] = 1;
            minp[i * pr[j]] = pr[j];
			if (i % pr[j] == 0)
            {
                phi[i * pr[j]] = phi[i] * pr[j];
                break;
            }
			phi[i * pr[j]] = phi[i] * phi[pr[j]];
		}
	}
}
void Init()
{
    ll n = 2e6;
    EulerSieve(n);
    visexp[1] = visexp[2] = visexp[4] = 1;
    for(const auto & p : pr)
    {
        if(p == 2)
            continue;
        ll k = p;
        while(k <= n)
        {
            visexp[k] = 1;
            if(2 * k <= n)
                visexp[2 * k] = 1;
            k *= p;
        }
    }
}
vector<ll> get_pf(ll n)
{
    vector<ll> ret;
    while(n > 1)
    {
        ll k = minp[n];
        ret.push_back(k);
        while(n % k == 0)
            n /= k;
    }
    return ret;
}
bool is_proot(ll x, ll n)
{
    ll ph = phi[n];
    if(__gcd(x, n) > 1)
        return 0;
    for(const auto & p : pf)
    {
        if(fpow(x, ph / p, n) == 1)
            return 0;
    }
    return 1;
}
void solve()
{
    ll n, d;
    cin >> n >> d;
    if(visexp[n] == 0)
    {
        cout << 0 << '\n';
        cout << '\n';
        return;
    }
    pf = get_pf(phi[n]);
    vector<ll> proot;
    ll prt = 0;
    for(int i = 1; i < n; ++i)
    {
        if(is_proot(i, n))
        {
            prt = i;
            break;
        }
    }
    ll cur = 1;
    for(ll i = 1; i <= phi[n]; ++i)
    {
        cur = cur * prt % n;
        if(__gcd(i, phi[n]) == 1)
            proot.push_back(cur);
    }
    sort(proot.begin(), proot.end());
    cout << phi[phi[n]] << '\n';
    for(int i = d - 1; i < proot.size(); i += d)
        cout << proot[i] << ' ';
    cout << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    Init();
    int _ = 1;
    cin >> _;
    while(_--)
        solve();
    return 0;
}