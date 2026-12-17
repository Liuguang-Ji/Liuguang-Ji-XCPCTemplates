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

// 任意模数 FPS 模板：卷积对 2 <= mod <= 1e9+9 精确；NTT 长度至多 2^21。
// inv/log/exp/pow/sqrt 要求相应的系数与整数在 mod 下可逆。
// 最常见用法是设置素数模数，且所求项数 <= mod。
struct MInt
{
    int x;
    static int mod;
    static bool prime;
    static vector<int> small_inv;

    static void set_mod(int p)
    {
        assert(2 <= p && p <= 1000000009);
        mod = p;
        prime = true;
        for (int d = 2; 1LL * d * d <= p; ++d)
            if (p % d == 0)
            {
                prime = false;
                break;
            }
        small_inv = {0, 1};
    }
    MInt(ll v = 0)
    {
        v %= mod;
        if (v < 0)
            v += mod;
        x = int(v);
    }
    int val() const { return x; }
    MInt operator-() const { return MInt(x ? mod - x : 0); }
    MInt &operator+=(MInt b)
    {
        x += b.x;
        if (x >= mod)
            x -= mod;
        return *this;
    }
    MInt &operator-=(MInt b)
    {
        x -= b.x;
        if (x < 0)
            x += mod;
        return *this;
    }
    MInt &operator*=(MInt b)
    {
        x = int(1LL * x * b.x % mod);
        return *this;
    }
    friend MInt operator+(MInt a, MInt b) { return a += b; }
    friend MInt operator-(MInt a, MInt b) { return a -= b; }
    friend MInt operator*(MInt a, MInt b) { return a *= b; }
    friend bool operator==(MInt a, MInt b) { return a.x == b.x; }
    friend bool operator!=(MInt a, MInt b) { return a.x != b.x; }
    friend istream &operator>>(istream &is, MInt &a)
    {
        ll v;
        is >> v;
        a = MInt(v);
        return is;
    }
    friend ostream &operator<<(ostream &os, MInt a) { return os << a.x; }
    MInt pow(ll k) const
    {
        MInt a = *this, r = 1;
        for (; k; k >>= 1, a *= a)
            if (k & 1)
                r *= a;
        return r;
    }
    MInt inv() const
    {
        assert(x);
        if (prime)
            return pow(mod - 2);
        ll a = x, b = mod, u = 1, v = 0;
        while (b)
        {
            ll t = a / b;
            a -= t * b;
            swap(a, b);
            u -= t * v;
            swap(u, v);
        }
        assert(a == 1); // 合数模数下仅对单位元存在逆元
        return MInt(u);
    }
    MInt &operator/=(MInt b) { return *this *= b.inv(); }
    friend MInt operator/(MInt a, MInt b) { return a /= b; }
    static MInt inv_int(int i)
    {
        assert(i > 0);
        if ((int)small_inv.size() <= i)
        {
            int old = small_inv.size();
            small_inv.resize(i + 1);
            for (int j = old; j <= i; ++j)
            {
                if (prime)
                {
                    assert(j < mod);
                    small_inv[j] = int(mod - 1LL * (mod / j) * small_inv[mod % j] % mod);
                }
                else
                {
                    small_inv[j] = MInt(j).inv().x;
                }
            }
        }
        return MInt(small_inv[i]);
    }
};
int MInt::mod = 998244353;
bool MInt::prime = true;
vector<int> MInt::small_inv = {0, 1};
using Z = MInt;

template <int P, int G = 3>
struct NTT
{
    static int power(int a, int k)
    {
        int r = 1;
        for (; k; k >>= 1, a = int(1LL * a * a % P))
            if (k & 1)
                r = int(1LL * r * a % P);
        return r;
    }
    static void transform(vector<int> &a, bool inverse)
    {
        int n = a.size();
        assert(n <= (P == 1004535809 ? (1 << 21) : (P == 998244353 ? (1 << 23) : (1 << 26))));
        static vector<int> rev, roots{0, 1};
        if ((int)rev.size() != n)
        {
            rev.resize(n);
            rev[0] = 0;
            for (int i = 1; i < n; ++i)
                rev[i] = (rev[i >> 1] >> 1) | ((i & 1) ? n / 2 : 0);
        }
        if ((int)roots.size() < n)
        {
            int k = __builtin_ctz((unsigned)roots.size());
            roots.resize(n);
            while ((1 << k) < n)
            {
                int e = power(G, (P - 1) >> (k + 1));
                for (int i = 1 << (k - 1); i < (1 << k); ++i)
                {
                    roots[2 * i] = roots[i];
                    roots[2 * i + 1] = int(1LL * roots[i] * e % P);
                }
                ++k;
            }
        }
        for (int i = 0; i < n; ++i)
            if (i < rev[i])
                swap(a[i], a[rev[i]]);
        for (int len = 1; len < n; len <<= 1)
            for (int block = 0; block < n; block += len * 2)
                for (int j = 0; j < len; ++j)
                {
                    int u = a[block + j];
                    int v = int(1LL * a[block + j + len] * roots[len + j] % P);
                    int x = u + v;
                    if (x >= P)
                        x -= P;
                    int y = u - v;
                    if (y < 0)
                        y += P;
                    a[block + j] = x;
                    a[block + j + len] = y;
                }
        if (inverse)
        {
            reverse(a.begin() + 1, a.end());
            int inv_n = power(n, P - 2);
            for (int &x : a)
                x = int(1LL * x * inv_n % P);
        }
    }
    static vector<int> multiply(const vector<int> &a, const vector<int> &b, int n)
    {
        vector<int> x(n), y(n);
        for (int i = 0; i < (int)a.size(); ++i)
            x[i] = a[i] % P;
        for (int i = 0; i < (int)b.size(); ++i)
            y[i] = b[i] % P;
        transform(x, false);
        transform(y, false);
        for (int i = 0; i < n; ++i)
            x[i] = int(1LL * x[i] * y[i] % P);
        transform(x, true);
        x.resize(a.size() + b.size() - 1);
        return x;
    }
};

vector<Z> convolution(const vector<Z> &a, const vector<Z> &b)
{
    if (a.empty() || b.empty())
        return {};
    int need = int(a.size() + b.size() - 1);
    vector<Z> result(need);
    if (min(a.size(), b.size()) <= 64)
    {
        for (int i = 0; i < (int)a.size(); ++i)
            for (int j = 0; j < (int)b.size(); ++j)
                result[i + j] += a[i] * b[j];
        return result;
    }
    constexpr int P1 = 998244353, P2 = 1004535809, P3 = 469762049;
    int n = 1;
    while (n < need)
        n <<= 1;
    assert(n <= (1 << 21));
    vector<int> aa(a.size()), bb(b.size());
    for (int i = 0; i < (int)a.size(); ++i)
        aa[i] = a[i].val();
    for (int i = 0; i < (int)b.size(); ++i)
        bb[i] = b[i].val();
    int p = Z::mod;
    if (p == P1)
    {
        auto c = NTT<P1>::multiply(aa, bb, n);
        for (int i = 0; i < need; ++i)
            result[i].x = c[i];
        return result;
    }
    if (p == P2)
    {
        auto c = NTT<P2>::multiply(aa, bb, n);
        for (int i = 0; i < need; ++i)
            result[i].x = c[i];
        return result;
    }
    if (p == P3)
    {
        auto c = NTT<P3>::multiply(aa, bb, n);
        for (int i = 0; i < need; ++i)
            result[i].x = c[i];
        return result;
    }
    auto c1 = NTT<P1>::multiply(aa, bb, n);
    auto c2 = NTT<P2>::multiply(aa, bb, n);
    auto c3 = NTT<P3>::multiply(aa, bb, n);
    static const int inv_p1_p2 = NTT<P2>::power(P1, P2 - 2);
    static const int inv_p1p2_p3 = NTT<P3>::power(int(1LL * P1 * P2 % P3), P3 - 2);
    ll p12_mod = 1LL * (P1 % p) * (P2 % p) % p;
    for (int i = 0; i < need; ++i)
    {
        ll t2 = (c2[i] - (ll)c1[i] + P2) % P2 * inv_p1_p2 % P2;
        ll low = c1[i] + 1LL * P1 * t2; // < P1*P2 < 2^63
        ll t3 = (c3[i] - low % P3 + P3) % P3 * inv_p1p2_p3 % P3;
        result[i].x = int((low % p + p12_mod * t3) % p);
    }
    return result;
}

struct Poly : vector<Z>
{
    using vector<Z>::vector;
    Poly(const vector<Z> &v) : vector<Z>(v) {}
    Poly(vector<Z> &&v) : vector<Z>(move(v)) {}

    Poly trunc(int k) const
    {
        assert(k >= 0);
        Poly r = *this;
        r.resize(k);
        return r;
    }
    Poly shift(int k) const
    {
        if (k >= 0)
        {
            Poly r = *this;
            r.insert(r.begin(), k, 0);
            return r;
        }
        if ((int)size() <= -k)
            return {};
        return Poly(begin() - k, end());
    }
    friend Poly operator+(const Poly &a, const Poly &b)
    {
        Poly c(max(a.size(), b.size()));
        for (int i = 0; i < (int)a.size(); ++i)
            c[i] += a[i];
        for (int i = 0; i < (int)b.size(); ++i)
            c[i] += b[i];
        return c;
    }
    friend Poly operator-(const Poly &a, const Poly &b)
    {
        Poly c(max(a.size(), b.size()));
        for (int i = 0; i < (int)a.size(); ++i)
            c[i] += a[i];
        for (int i = 0; i < (int)b.size(); ++i)
            c[i] -= b[i];
        return c;
    }
    friend Poly operator-(Poly a)
    {
        for (Z &v : a)
            v = -v;
        return a;
    }
    friend Poly operator*(const Poly &a, const Poly &b) { return Poly(convolution(a, b)); }
    friend Poly operator*(Poly a, Z b)
    {
        for (Z &v : a)
            v *= b;
        return a;
    }
    friend Poly operator*(Z b, Poly a) { return a * b; }
    friend Poly operator/(Poly a, Z b) { return a * b.inv(); }
    Poly &operator+=(const Poly &b) { return *this = *this + b; }
    Poly &operator-=(const Poly &b) { return *this = *this - b; }
    Poly &operator*=(const Poly &b) { return *this = *this * b; }
    Poly &operator*=(Z b) { return *this = *this * b; }
    Poly &operator/=(Z b) { return *this = *this / b; }

    Poly deriv() const
    {
        if (empty())
            return {};
        Poly r(size() - 1);
        for (int i = 1; i < (int)size(); ++i)
            r[i - 1] = (*this)[i] * Z(i);
        return r;
    }
    Poly integr() const
    {
        Poly r(size() + 1);
        for (int i = 0; i < (int)size(); ++i)
            r[i + 1] = (*this)[i] * Z::inv_int(i + 1);
        return r;
    }
    Poly inv(int m) const
    {
        if (!m)
            return {};
        assert(!empty());
        Poly x{(*this)[0].inv()};
        for (int k = 1; k < m; k <<= 1)
        {
            int nxt = min(k << 1, m);
            x = (x * (Poly{2} - (trunc(nxt) * x).trunc(nxt))).trunc(nxt);
        }
        return x.trunc(m);
    }
    friend Poly operator/(Poly a, Poly b)
    {
        while (!a.empty() && a.back() == 0)
            a.pop_back();
        while (!b.empty() && b.back() == 0)
            b.pop_back();
        assert(!b.empty() && b.back() != 0);
        if (a.size() < b.size())
            return Poly{0};
        int k = int(a.size() - b.size() + 1);
        reverse(a.begin(), a.end());
        reverse(b.begin(), b.end());
        Poly q = (a.trunc(k) * b.trunc(k).inv(k)).trunc(k);
        reverse(q.begin(), q.end());
        return q;
    }
    friend Poly operator%(const Poly &a, const Poly &b) { return a - b * (a / b); }
    Poly &operator/=(const Poly &b) { return *this = *this / b; }
    Poly &operator%=(const Poly &b) { return *this = *this % b; }
    Poly log(int m) const
    {
        if (!m)
            return {};
        assert(!empty() && (*this)[0] == 1);
        return (deriv() * inv(m)).trunc(m - 1).integr().trunc(m);
    }
    Poly exp(int m) const
    {
        if (!m)
            return {};
        assert(empty() || (*this)[0] == 0);
        Poly x{1};
        for (int k = 1; k < m; k <<= 1)
        {
            int nxt = min(k << 1, m);
            x = (x * (Poly{1} - x.log(nxt) + trunc(nxt))).trunc(nxt);
        }
        return x.trunc(m);
    }
    Poly pow(ll k, int m) const
    {
        assert(k >= 0);
        if (!m)
            return {};
        if (!k)
            return Poly{1}.trunc(m);
        int i = 0;
        while (i < (int)size() && (*this)[i] == 0)
            ++i;
        if (i == (int)size() || 1LL * i * k >= m)
            return Poly(m);
        Z lead = (*this)[i];
        Poly f = shift(-i) * lead.inv();
        return ((f.log(m - i * k) * Z(k)).exp(m - i * k).shift(i * k) * lead.pow(k)).trunc(m);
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
    Poly sqrt(int m) const
    { // 仅支持常数项为 1、模数为奇素数的情形
        if (!m)
            return {};
        assert(Z::prime && (Z::mod & 1) && !empty() && (*this)[0] == 1);
        Poly x{1};
        Z half = Z(2).inv();
        for (int k = 1; k < m; k <<= 1)
        {
            int nxt = min(k << 1, m);
            x = ((x + (trunc(nxt) * x.inv(nxt)).trunc(nxt)) * half).trunc(nxt);
        }
        return x.trunc(m);
    }
};

// #ifdef DEMO_P4245
// int main() { // g++ -O2 -std=c++17 -DDEMO_P4245 any_mod_poly.cpp
//     ios::sync_with_stdio(false); cin.tie(nullptr);
//     int n, m, p; cin >> n >> m >> p;
//     Z::set_mod(p);
//     Poly a(n + 1), b(m + 1);
//     for (Z &x : a) cin >> x;
//     for (Z &x : b) cin >> x;
//     Poly c = a * b;
//     for (int i = 0; i <= n + m; ++i)
//         cout << c[i] << (i == n + m ? '\n' : ' ');
// }
// #else
// int main() { // 默认：牛客「三轮」
//     ios::sync_with_stdio(false); cin.tie(nullptr);
//     Z::set_mod(19260817);
//     int n, m; cin >> n >> m;
//     vector<int> has(m + 1);
//     for (int i = 0, v; i < n; ++i) {
//         cin >> v;
//         if (v <= m) ++has[v];
//     }
//     Poly a(m + 1);
//     Z::inv_int(m); // 线性预处理整数逆元
//     for (int v = 1; v <= m; ++v)
//         if (has[v])
//             for (int j = v; j <= m; j += v)
//                 a[j] += Z(has[v]) * Z::inv_int(j / v);
//     Poly b = a.exp(m + 1);
//     Z ans = 0;
//     for (int i = 1; i <= m; ++i) ans += b[i];
//     cout << ans << '\n';
// }
// #endif
