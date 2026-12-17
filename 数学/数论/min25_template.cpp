// https://www.luogu.com.cn/problem/P5325
#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e5 + 10;
const ll MOD = 1e9 + 7;
const ll INF = 0x3f3f3f3f3f3f3f3f;

/*
Min25<T>：T 可以是 ll，也可以是自己的取模类。
  Min25<T> solver(n, c, f);
  solver.sum() 返回 T，已包含 f(1)=1；n=0 时返回 0。

条件：f 积性，f(1)=1，f(p)=sum c[d]*p^d 为固定低阶多项式。
      f(p,e,pe) 返回 T 类型的 f(p^e)，pe 是真实整数 p^e。
      e=1 时必须与 c 一致；回调在构造期间使用，不会被保存。

T=ll：不取模；所有预处理和筛法中间值都必须在 ll 范围内。
      即使最终答案很小，单项式幂和也可能溢出。
      仅组合数的乘除临时使用 lll，不代表整个模板防溢出。
T=取模类：支持从 ll 构造，以及 + - * / ==。
      模数为质数时须满足 MOD > D+1；不要求 n < MOD。
      更一般地，1..D+1 必须都可逆，模数须在构造前设置好。
      模数不从这里的全局 MOD 读取，而由取模类自身决定。

固定低阶次数、O(1) 类型运算及回调时：
  构造 O(n^(3/4)/log n) 时间、O(sqrt n) 空间；sum() 为 O(1)。
*/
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

template <class T>
struct Min25
{
    bool onlyprime = 0;
    ll n, s = 0;
    vector<ll> w;
    vector<T> ans;
    vector<int> id1, id2;
    int id(ll x) const { return x <= s ? id1[x] : id2[n / x]; }
    template <class F>
    Min25(ll n, vector<T> c, F f, bool only = 0) : n(n), onlyprime(only)
    {
        assert(n >= 0);
        if (!n)
            return;
        if (c.empty())
            c.push_back(T(0));
        while (c.size() > 1 && c.back() == T(0))
            c.pop_back();
        int D = (int)c.size() - 1;
        vector<int> deg;
        for (int d = 0; d <= D; ++d)
            if (!(c[d] == T(0)))
                deg.push_back(d);
        int K = (int)deg.size();

        // S_d(x)=sum_k dif[d][k]*C(x,k)，差分系数无需除法。
        vector<vector<T>> dif(K);
        for (int t = 0; t < K; ++t)
        {
            int m = deg[t] + 1;
            vector<T> y(m + 1, T(0));
            for (int i = 1; i <= m; ++i)
                y[i] = y[i - 1] + fpow(T(i), deg[t]);
            for (int k = 0; k <= m; ++k)
            {
                dif[t].push_back(y[0]);
                for (int i = 0; i < m - k; ++i)
                    y[i] = y[i + 1] - y[i];
            }
        }
        vector<T> inv(D + 2, T(0)), binom(D + 2, T(0));
        if constexpr (!is_integral_v<T>)
            for (int k = 1; k <= D + 1; ++k)
                inv[k] = T(1) / T(k);
        s = sqrtl(n);
        while (s + 1 <= n / (s + 1))
            ++s;
        while (s > n / s)
            --s;
        assert(s <= (INT_MAX - 2) / 2);
        id1.resize(s + 1);
        id2.resize(s + 1);
        vector<int> p;
        vector<bool> vis(s + 1);
        for (int i = 2; i <= s; ++i)
        {
            if (!vis[i])
                p.push_back(i);
            for (int x : p)
            {
                if (1ll * i * x > s)
                    break;
                vis[i * x] = true;
                if (i % x == 0)
                    break;
            }
        }
        for (ll l = 1; l <= n;)
        {
            ll v = n / l;
            (v <= s ? id1[v] : id2[n / v]) = (int)w.size();
            w.push_back(v);
            if (v == 1)
                break;
            l = n / v + 1;
        }
        int q = (int)w.size(), pc = (int)p.size();
        vector<vector<T>> g(K, vector<T>(q, T(0)));
        vector<T> sp(K, T(0)), pw(K, T(0)), pref(pc + 1, T(0));
        ans.assign(q, T(0));
        if (K)
            for (int i = 0; i < q; ++i)
            {
                int m = (int)min<ll>(D + 1, w[i]);
                binom[0] = T(1);
                for (int k = 1; k <= m; ++k)
                {
                    if constexpr (is_integral_v<T>)
                        binom[k] = T((lll)binom[k - 1] * (w[i] - k + 1) / k);
                    else
                        binom[k] = binom[k - 1] * T(w[i] - k + 1) * inv[k];
                }
                for (int t = 0; t < K; ++t)
                {
                    T res = T(0);
                    for (int k = 1; k <= min(m, deg[t] + 1); ++k)
                        res = res + dif[t][k] * binom[k];
                    g[t][i] = res - T(1);
                }
            }
        // 正序筛质数和；不同单项式共用一次商下标计算。
        for (int j = 0; j < pc; ++j)
        {
            pref[j + 1] = pref[j];
            for (int t = 0; t < K; ++t)
            {
                pw[t] = fpow(T(p[j]), deg[t]);
                pref[j + 1] = pref[j + 1] + c[deg[t]] * pw[t];
            }
            if (K)
                for (int i = 0; i < q && 1ll * p[j] * p[j] <= w[i]; ++i)
                {
                    int k = id(w[i] / p[j]);
                    for (int t = 0; t < K; ++t)
                        g[t][i] = g[t][i] - pw[t] * (g[t][k] - sp[t]);
                }
            for (int t = 0; t < K; ++t)
                sp[t] = sp[t] + pw[t];
        }
        for (int t = 0; t < K; ++t)
            for (int i = 0; i < q; ++i)
                ans[i] = ans[i] + c[deg[t]] * g[t][i];
        if(onlyprime)
            return;
        // 逆序补合数，纯质数幂单独补上。
        vector<ll> pe{1};
        vector<T> fp{T(1)};
        for (int j = pc - 1; j >= 0; --j)
        {
            pe.resize(1);
            fp.resize(1, T(1));
            for (ll v = p[j], e = 1;; ++e)
            {
                pe.push_back(v);
                fp.push_back(T(f(p[j], (int)e, v)));
                if (v > n / p[j])
                    break;
                v *= p[j];
            }
            assert(fp[1] == pref[j + 1] - pref[j]);
            for (int i = 0; i < q && 1ll * p[j] * p[j] <= w[i]; ++i)
            {
                T res = ans[i];
                for (int e = 1; e + 1 < (int)pe.size() && pe[e + 1] <= w[i]; ++e)
                    res = res + fp[e] * (ans[id(w[i] / pe[e])] - pref[j + 1]) + fp[e + 1];
                ans[i] = res;
            }
        }
    }
    // O(1) 查询 floor(n/k) 处的前缀和
    T query(ll k = 1) const 
    {
        assert(k >= 1);
        if (k > n) return T(0);
        T res = ans[id(n / k)];
        return onlyprime ? res : res + T(1);
    }
};
void solve()
{
    ll n;
    cin >> n;
    Min25<Z> solver(n, {0, -1, 1}, [](ll, int e, ll pe) -> ll { return pe % MOD * (pe % MOD - 1) % MOD; });
    cout << solver.query() << '\n';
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