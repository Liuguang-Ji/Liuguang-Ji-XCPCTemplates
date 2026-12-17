// https://www.luogu.com.cn/problem/P4718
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

struct Pollard_Rho
{
    ll n;
    mt19937_64 rng;

    Pollard_Rho(ll _n) : n(_n) { rng.seed(time(0)); }

    ll gcd(ll a, ll b) { return b ? gcd(b, a % b) : a; }
    lll fpow(lll a, lll b, lll mod)
    {
        lll ret = 1;
        while (b)
        {
            if (b & 1)
                ret = ret * a % mod;
            a = a * a % mod;
            b >>= 1;
        }
        return ret % mod;
    }
    vector<ll> test = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    // 基于 Miller_Rabin 的工业级大质数判定法 O(klog^3n) -> O(klogn)(1e18内)
    bool is_prime(lll n)
    {
        if (n < 2)
            return 0;
        if ((n & 1) == 0)
            return n == 2;
        lll d = n - 1, s = 0;
        while ((d & 1) == 0)
            d >>= 1, ++s;
        for (ll a : test)
        {
            a %= n;
            if (a == 0)
                continue;
            lll x = fpow(a, d, n);
            if (x == 1)
                continue;
            for (lll r = 1; r <= s && x != n - 1; ++r)
                x = x * x % n;
            if (x != n - 1)
                return 0;
        }
        return 1;
    }
    // 判定给定数字是否是质数幂 O(klogn)
    ll is_primepow(ll n)
    {
        ll p = 0;
	    for(const auto & a : test)
        {
    		ll b = fpow(a, n, n);
		    p = gcd(p, gcd(abs(b - a), n));
	        if(p == 1)
                return -1;
	        if(is_prime(p))
                break;
        }
        if(!is_prime(p))
            return -1;
        while(n != 1)
        {
            if(n % p != 0)
                return -1;
            n /= p;
        }
        return p;
    }
    //获取 x 的一个因数 O(n^(1/4)) 这里做了gcd的优化省了一个log
    ll findFactor(ll x)
    {
        if (x % 2 == 0)
            return 2;
        if (x % 3 == 0)
            return 3;
        ll x0 = 0, y = 0, c = rng() % (x - 1) + 1;
        ll prd = 1, g = 1;
        for (ll i = 1; ; i <<= 1)
        {
            y = x0;
            for (ll j = 1; j <= i; j++)
            {
                x0 = ((lll)x0 * x0 + c) % x;
                prd = (lll)prd * abs(x0 - y) % x;
                if (j % 127 == 0)// 每 127 步做一次 gcd
                {
                    g = gcd(prd, x);
                    if (g > 1)
                        return g;
                }
            }
            g = gcd(prd, x);
            if (g > 1)
                return g;
        }
    }
    vector<ll> factorize() // 分解质因数 O(n^(1/4)logn)
    {
        if (n == 1)
            return {};
        vector<ll> factors;
        queue<ll> q;
        q.push(n);
        while (!q.empty())
        {
            ll x = q.front();
            q.pop();
            if (x == 1)
                continue;
            if (is_prime(x))
            {
                factors.push_back(x);
                continue;
            }
            ll f = findFactor(x);
            while (f == x || f == 1)
                f = findFactor(x);
            q.push(f), q.push(x / f);
        }
        sort(factors.begin(), factors.end());
        return factors;
    }
};
vector<pll> getprimefac(ll n)
{
    Pollard_Rho pol(n);
    vector<ll> fac = pol.factorize();
    int l = 0, r = 0;
    vector<pll> ret;
    while(l < fac.size())
    {
        while(r < fac.size() && fac[l] == fac[r])
            r++;
        ret.push_back({fac[l], r - l});
        l = r;
    }
    return ret;
}
void dfs(int dep, ll cur, vector<pll> & fac, vector<ll> & ret)
{
    if(dep == fac.size())
    {
        ret.push_back(cur);
        return;
    }
    ll tmp = cur;
    auto [x, y] = fac[dep];
    for(int i = 0; i < y; ++i)
    {
        cur *= x;
        dfs(dep + 1, cur, fac, ret);
    }
}
vector<ll> getfac(ll n)
{
    vector<pll> fac = getprimefac(n);
    vector<ll> ret;
    dfs(0, 1, fac, ret);
    return ret;
}
void solve()
{
    ll n;
    cin >> n;
    Pollard_Rho pr(n);
    if (pr.is_prime(n))
        cout << "Prime\n";
    else
    {
        vector<ll> fac = pr.factorize();
        cout << fac.back() << '\n';
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    ll _ = 1;
    cin >> _;
    while (_--)
        solve();
    return 0;
}
