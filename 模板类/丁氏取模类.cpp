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

template <class T>
T power(T a, ll b)
{
    T res = 1;
    for (; b; b /= 2, a *= a)
    {
        if (b % 2)
        {
            res *= a;
        }
    }
    return res;
}

template <int mod>
struct ModNum
{
    int x;

    int norm_(int x)
    {
        if (x < 0)
            x += mod;
        if (x >= mod)
            x -= mod;
        return x;
    }
    ModNum(int x = 0) : x(norm_(x)) {}
    ModNum(ll x) : x(norm_((int)(x % mod))) {}
    int val() const
    {
        return x;
    }
    ModNum operator-() const
    {
        return ModNum(norm_(mod - x));
    }
    ModNum inv() const
    {
        assert(x != 0);
        return power(*this, mod - 2);
    }
    ModNum &operator*=(const ModNum &rhs)
    {
        x = ll(x) * rhs.x % mod;
        return *this;
    }
    ModNum &operator+=(const ModNum &rhs)
    {
        x = norm_(x + rhs.x);
        return *this;
    }
    ModNum &operator-=(const ModNum &rhs)
    {
        x = norm_(x - rhs.x);
        return *this;
    }
    ModNum &operator/=(const ModNum &rhs)
    {
        return *this *= rhs.inv();
    }
    friend ModNum operator*(const ModNum &lhs, const ModNum &rhs)
    {
        ModNum res = lhs;
        res *= rhs;
        return res;
    }
    friend ModNum operator+(const ModNum &lhs, const ModNum &rhs)
    {
        ModNum res = lhs;
        res += rhs;
        return res;
    }
    friend ModNum operator-(const ModNum &lhs, const ModNum &rhs)
    {
        ModNum res = lhs;
        res -= rhs;
        return res;
    }
    friend ModNum operator/(const ModNum &lhs, const ModNum &rhs)
    {
        ModNum res = lhs;
        res /= rhs;
        return res;
    }
    friend std::istream &operator>>(std::istream &is, ModNum &a)
    {
        ll v;
        is >> v;
        a = ModNum(v);
        return is;
    }
    friend std::ostream &operator<<(std::ostream &os, const ModNum &a)
    {
        return os << a.val();
    }
};
using Z = ModNum<MOD>;

vector<Z> product(1e6 + 1, 1);
Z comb(int a, int b)
{
    return product[a] / product[b] / product[a - b];
}
void Init()
{
    ll n = 1e6;
    product[0] = 1;
    for (int i = 1; i <= n; i++)
        product[i] = product[i - 1] * i;
}
void solve()
{

}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while(_--)
        solve();
    return 0;
}
