#include <bits/stdc++.h>
#include <cassert>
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
T fpow(T a, ll b)
{
    T res = 1;
    while (b)
    {
        if (b & 1)
            res = res * a;
        a = a * a;
        b >>= 1;
    }
    return res;
}
template <int P>
struct MInt
{
    int x = 0;
    MInt() = default;
    template <class T>
    MInt(T v) : x(v % P) { if (x < 0) x += P; }
    int val() const { return x; }
    MInt operator-() const { return MInt() -= *this; }
    MInt pow(ll b) const { return fpow(*this, b); }
    MInt inv() const
    {
        assert(x);
        return pow(P - 2);
    }
    MInt &operator+=(MInt a)
    {
        unsigned s = unsigned(x) + a.x;
        x = s >= P ? s - P : s;
        return *this;
    }
    MInt &operator-=(MInt a)
    {
        if ((x -= a.x) < 0)
            x += P;
        return *this;
    }
    MInt &operator*=(MInt a)
    {
        x = ull(x) * a.x % P;
        return *this;
    }
    MInt &operator/=(MInt a) { return *this *= a.inv(); }
    friend MInt operator + (MInt a, MInt b) { return a += b; }
    friend MInt operator - (MInt a, MInt b) { return a -= b; }
    friend MInt operator * (MInt a, MInt b) { return a *= b; }
    friend MInt operator / (MInt a, MInt b) { return a /= b; }
    friend bool operator == (MInt a, MInt b) { return a.x == b.x; }
    friend bool operator != (MInt a, MInt b) { return a.x != b.x; }
    friend istream &operator>>(istream &is, MInt &a)
    {
        ll v;
        if (is >> v)
            a = MInt(v);
        return is;
    }
    friend ostream &operator<<(ostream &os, MInt a) { return os << a.val(); }
};
using Z = MInt<MOD>;

void solve()
{
    Z x = (ll)MOD + 10;
    cout << (Z)x << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_--)
        solve();
    return 0;
}