// 多项式乘法FFT NTT https://www.luogu.com.cn/problem/P3803
// NTT https://atcoder.jp/contests/practice2/tasks/practice2_f
// 高精度乘法 https://www.luogu.com.cn/problem/P1919
// 多项式求逆 https://www.luogu.com.cn/problem/P4238
// 多项式ln https://www.luogu.com.cn/problem/P4725
// 多项式exp https://www.luogu.com.cn/problem/P4726
// 多项式开根 https://www.luogu.com.cn/problem/P5205
// 多项式快速幂 https://www.luogu.com.cn/problem/P5245
// 多项式快速幂加强 https://www.luogu.com.cn/problem/P5273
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

const Z G = 3;

void ntt(vector<Z> &A, int n, int op)
{
    if (n == 1) return;
    assert(n <= (1 << 23));
    static vector<int> r;
    static vector<Z> g{0, 1};
    if (r.size() != n)
    {
        r.resize(n);
        for (int i = 0; i < n; i++)
            r[i] = (r[i / 2] / 2) | ((i % 2) ? n / 2 : 0);
    }
    for (int i = 0; i < n; i++)
        if (i < r[i])
            swap(A[i], A[r[i]]);
    if (g.size() < n)
    {
        int k = __builtin_ctz((int)g.size());
        g.resize(n);
        while ((1 << k) < n)
        {
            Z w = fpow(G, (MOD - 1) >> (k + 1));
            for (int j = 1 << (k - 1); j < (1 << k); j++)
            {
                g[j << 1] = g[j];
                g[j << 1 | 1] = g[j] * w;
            }
            ++k;
        }
    }
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = 0; j < len; j++)
            {
                Z x = A[i + j], y = g[len + j] * A[i + j + len];
                A[i + j] = x + y;
                A[i + j + len] = x - y;
            }
    if (op == -1)
    {
        reverse(A.begin() + 1, A.end());
        Z inv_n = Z(n).inv();
        for (auto &x : A)
            x *= inv_n;
    }
}

struct Poly : public std::vector<Z>
{
    Poly() : std::vector<Z>() {}
    Poly(int n) : std::vector<Z>(n) {}
    Poly(int n, Z v) : std::vector<Z>(n, v) {}
    Poly(const std::vector<Z> &a) : std::vector<Z>(a) {}
    Poly(const std::initializer_list<Z> &a) : std::vector<Z>(a) {}

    template <class InputIt, class = std::_RequireInputIter<InputIt>>
    Poly(InputIt first, InputIt last) : std::vector<Z>(first, last) {}

    template <class F>
    Poly(int n, F f) : std::vector<Z>(n)
    {
        for (int i = 0; i < n; i++)
            (*this)[i] = f(i);
    }

    Poly shift(int k) const // 多项式乘 x^k
    {
        if (k >= 0)
        {
            Poly b(size() + k);
            copy(begin(), end(), b.begin() + k);
            return b;
        }
        if (size() <= -k)
            return Poly();
        return Poly(begin() + (-k), end());
    }
    Poly trunc(int k) const // 多项式保留 k 项，即次数小于 k
    {
        Poly f(begin(), begin() + min<int>(k, size()));
        f.resize(k);
        return f;
    }
    friend Poly operator+(const Poly &a, const Poly &b)
    {
        Poly res(max(a.size(), b.size()));
        for (int i = 0; i < a.size(); ++i)
            res[i] += a[i];
        for (int i = 0; i < b.size(); ++i)
            res[i] += b[i];
        return res;
    }
    friend Poly operator-(const Poly &a, const Poly &b)
    {
        Poly res(std::max(a.size(), b.size()));
        for (int i = 0; i < a.size(); ++i)
            res[i] += a[i];
        for (int i = 0; i < b.size(); ++i)
            res[i] -= b[i];
        return res;
    }
    friend Poly operator-(const Poly &a)
    {
        Poly res(a.size());
        for (int i = 0; i < res.size(); ++i)
            res[i] = -a[i];
        return res;
    }
    friend Poly operator*(Poly a, Poly b)
    {
        if (a.size() == 0 || b.size() == 0)
            return Poly();
        if (a.size() < b.size())
            std::swap(a, b);
        int n = 1, tot = a.size() + b.size() - 1;
        while (n < tot)
            n *= 2;
        if (n > (1 << 23) || b.size() <= 32 ||
           1LL * a.size() * b.size() <= 4096 || (b.size() < 128 && a.size() >= 512))
        {
            Poly c(a.size() + b.size() - 1);
            for (int i = 0; i < a.size(); i++)
                for (int j = 0; j < b.size(); j++)
                    c[i + j] += a[i] * b[j];
            return c;
        }
        a.resize(n), b.resize(n);
        ntt(a, n, 1), ntt(b, n, 1);
        for (int i = 0; i < n; ++i)
            a[i] *= b[i];
        ntt(a, n, -1);
        a.resize(tot);
        return a;
    }
    friend Poly operator*(Poly b, Z a)
    {
        for(Z & p : b)
            p *= a;
        return b;
    }
    friend Poly operator*(Z b, Poly a) { return a * b; }
    friend Poly operator/(Poly a, Z b) { return a * b.inv(); }
    Poly &operator+=(Poly b) { return (*this) = (*this) + b; }
    Poly &operator-=(Poly b) { return (*this) = (*this) - b; }
    Poly &operator*=(Poly b) { return (*this) = (*this) * b; }
    Poly &operator*=(Z b) { return (*this) = (*this) * b; }
    Poly &operator/=(Z b) { return (*this) = (*this) / b; }

    Poly deriv() const
    {
        if (empty())
            return Poly();
        Poly res(size() - 1);
        for (int i = 0; i < size() - 1; ++i)
            res[i] = (i + 1) * (*this)[i + 1];
        return res;
    }
    Poly integr() const
    {
        static vector<Z> invs{0, 1};
        assert(size() < MOD);
        if (invs.size() <= size())
        {
            int old = invs.size();
            invs.resize(size() + 1);
            for (int i = old; i <= size(); i++)
                invs[i] = -Z(MOD / i) * invs[MOD % i];
        }
        Poly res(this->size() + 1);
        for (int i = 0; i < size(); ++i)
            res[i + 1] = (*this)[i] * invs[i + 1];
        return res;
    }
    Poly inv(int m) const
    {
        if (m == 0) return {};
        assert(!empty() && (*this)[0] != 0);
        Poly x{(*this)[0].inv()};
        for (int k = 1; k < m; k <<= 1)
        {
            int nxt = min(k << 1, m);
            x = (x * (Poly{2} - (trunc(nxt) * x).trunc(nxt))).trunc(nxt);
        }
        return x.trunc(m);
    }
    friend Poly operator / (Poly a, Poly b)
    {
        while(a.size() && a.back() == 0)
            a.pop_back();
        while(b.size() && b.back() == 0)
            b.pop_back();
        
        int n = (int)a.size() - 1, m = (int)b.size() - 1;
        assert(m != -1);
        if(n == -1 || n < m)
            return Poly{0};
        reverse(a.begin(), a.end());
        reverse(b.begin(), b.end());
        Poly c = (a * b.inv(n - m + 1)).trunc(n - m + 1);
        reverse(c.begin(), c.end());
        return c;
    }
    friend Poly operator % (Poly a, Poly b) { return a - b * (a / b); }
    Poly &operator /= (Poly b) { return (*this) = (*this) / b; }
    Poly &operator %= (Poly b) { return (*this) = (*this) % b; }
    Poly log(int m) const { return (deriv() * inv(m)).integr().trunc(m); }// 要求常数项为 1
    Poly exp(int m) const // 要求常数项为 0
    {
        Poly x{1};
        for (int k = 1; k < m; k <<= 1)
        {
            int nxt = min(k << 1, m);
            x = (x * (Poly{1} - x.log(nxt) + trunc(nxt))).trunc(nxt);
        }
        return x.trunc(m);
    }
    Poly pow(int k, int m) const
    {
        int i = 0;
        while (i < this->size() && (*this)[i] == 0)
            ++i;
        if (i == this->size() || i > (m - 1) / k)
            return Poly(m);
        Z v = (*this)[i];
        auto f = shift(-i) * v.inv();
        return ((f.log(m - i * k) * Z(k)).exp(m - i * k).shift(i * k) * fpow(v, k)).trunc(m);
    }
    Poly pow2(ll k, int m) const
    {
        assert(k >= 0);
        Poly base = trunc(m), ans{1};
        for (; k; k >>= 1)
        {
            if (k & 1)
                ans = (ans * base).trunc(m);
            if (k > 1)
                base = (base * base).trunc(m);
        }
        return ans.trunc(m);
    }
    Poly sqrt(int m) const // 要求常数项为 1
    {
        Poly x{1};
        int k = 1;
        while (k < m)
        {
            k = min(k << 1, m);
            x = ((x + (trunc(k) * x.inv(k)).trunc(k)) * Z((MOD + 1) / 2)).trunc(k);
        }
        return x.trunc(m);
    }
};
void solve()
{
    ll n, m;
    cin >> n >> m;
    Poly a(n + 1), b(m + 1);
    for (int i = 0; i <= n; ++i)
        cin >> a[i];
    for (int i = 0; i <= m; ++i)
        cin >> b[i];
    a *= b;
    for (int i = 0; i <= n + m; ++i)
        cout << a[i] << " ";
    cout << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    int _ = 1;
    //  cin >> _;
    while (_--)
        solve();
    return 0;
}