// https://www.luogu.com.cn/problem/SP4948
// https://www.luogu.com.cn/problem/SP4941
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

ostream & operator << (ostream & os, lll n)
{
    string s;
    while(n)
    {
        s += '0' + n % 10;
        n /= 10;
    }
    reverse(s.begin(), s.end());
    return os << s;
}
istream & operator >> (istream & in, lll & n)
{
    string s;
    in >> s;
    int i = 0;
    bool neg = (s[0] == '-');
    if (neg || s[0] == '+')
        ++i;
    n = 0;
    for (; i < s.size(); i++)
        n = n * 10 + (s[i] - '0');
    if (neg)
        n = -n;
    return in;
}

// 全 lll + i64随机数拼接大数 + 快速乘
struct Pollard_Rho
{
    lll n;
    mt19937_64 rng;

    Pollard_Rho(lll _n) : n(_n) { rng.seed(time(0)); }

    lll gcd(lll a, lll b) { return b ? gcd(b, a % b) : a; }

    lll rand_lll(lll m)
    {
        unsigned __int128 res = rng();
        res = (res << 64) | rng();
        return (lll)(res % m);
    }
    lll fmul(lll a, lll b, lll mod)
    {
        lll ret = 0;
        while(b)
        {
            if(b & 1)
                ret = (ret + a) % mod;
            a = (a + a) % mod;
            b >>= 1;
        }
        return ret;
    }
    lll fpow(lll a, lll b, lll mod)
    {
        lll ret = 1;
        while(b)
        {
            if(b & 1)
                ret = fmul(a, ret, mod) % mod;
            a = fmul(a, a, mod) % mod;
            b >>= 1;
        }
        return ret;
    }
    vector<ll> p = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    // 或者使用确定性测试基：{2, 325, 9375, 28178, 450775, 9780504, 1795265022}

    bool Miller_Rabin(lll n)
    {
        if (n < 3 || n % 2 == 0)
            return n == 2;
        lll u = n - 1, t = 0;
        while (u % 2 == 0)
            u /= 2, ++t;
        for (auto a : p)
        {
            if (n == a)
                return 1;
            if (n % a == 0)
                return 0;
            lll v = fpow(a, u, n);
            if (v == 1)
                continue;
            lll s = 1;
            for (; s <= t; ++s)
            {
                if (v == n - 1)
                    break;
                v = v * v % n;
            }
            if (s > t)
                return 0;
        }
        return 1;
    }
    lll findFactor(lll x)
    {
        if (x % 2 == 0)
            return 2;
        if (x % 3 == 0)
            return 3;
        lll x0 = 0, y = 0, c = rand_lll(x - 1) + 1;
        lll prd = 1, g = 1;

        for (lll i = 1; ; i <<= 1)
        {
            y = x0;
            for (lll j = 1; j <= i; j++)
            {
                x0 = (fmul(x0, x0, x) + c) % x;
                prd = fmul(prd, abs(x0 - y), x);
                // 每 127 步做一次 gcd
                if (j % 127 == 0)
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
    vector<lll> factorize()
    {
        if (n == 1)
            return {};
        vector<lll> factors;
        queue<lll> q;
        q.push(n);
        while (!q.empty())
        {
            lll x = q.front();
            q.pop();
            if (x == 1)
                continue;
            if (Miller_Rabin(x))
            {
                factors.push_back(x);
                continue;
            }
            lll f = findFactor(x);
            while (f == x || f == 1)
                f = findFactor(x);
            q.push(f), q.push(x / f);
        }
        sort(factors.begin(), factors.end());
        return factors;
    }
};

lll n;

void Init()
{
    
}
void solve()
{
    Pollard_Rho pr(n);
    vector<lll> fac = pr.factorize();
    ll l = 0, r = 0;
    while(l < fac.size())
    {
        while(r < fac.size() && fac[l] == fac[r])
            r++;
        cout << fac[l] << "^" << r - l << " ";
        l = r;
    }
    cout << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    Init();
    int _ = 1;
  //  cin >> _;
    while(1)
    {
        cin >> n;
        if(n == 0)
            break;
        solve();
    }
    return 0;
}