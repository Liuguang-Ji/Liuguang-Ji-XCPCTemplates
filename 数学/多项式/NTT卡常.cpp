// https://www.luogu.com.cn/problem/P3803
// https://atcoder.jp/contests/practice2/tasks/practice2_f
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

ll fpow(ll a, ll b, ll mod = MOD)
{
    ll ret = 1;
    while (b)
    {
        if (b & 1)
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
const ll G = 3, Gi = Inv(G);

// 卡常 NTT，变量全部为 ll
void ntt(vector<ll> &A, ll n, ll op)
{
    static array<ll, 30> root, iroot, rate2, irate2, rate3, irate3;
    static bool ok = 0;
    if (!ok)
    {
        ok = 1;
        root[23] = 31;
        iroot[23] = Inv(root[23]);
        for (ll i = 22; i >= 0; i--)
        {
            root[i] = root[i + 1] * root[i + 1] % MOD;
            iroot[i] = iroot[i + 1] * iroot[i + 1] % MOD;
        }
        ll prod = 1, iprod = 1;
        for (ll i = 0; i <= 21; i++)
        {
            rate2[i] = root[i + 2] * prod % MOD;
            irate2[i] = iroot[i + 2] * iprod % MOD;
            prod = prod * iroot[i + 2] % MOD;
            iprod = iprod * root[i + 2] % MOD;
        }
        prod = 1, iprod = 1;
        for (ll i = 0; i <= 20; i++)
        {
            rate3[i] = root[i + 3] * prod % MOD;
            irate3[i] = iroot[i + 3] * iprod % MOD;
            prod = prod * iroot[i + 3] % MOD;
            iprod = iprod * root[i + 3] % MOD;
        }
    }
    ll h = __lg(n);
    if (op == 1)
    {
        ll len = 0;
        while (len < h)
        {
            if (h - len == 1)
            {
                ll p = 1LL << (h - len - 1), rot = 1;
                for (ll s = 0; s < (1LL << len); s++)
                {
                    ll offset = s << (h - len);
                    for (ll i = 0; i < p; i++)
                    {
                        ll l = A[i + offset];
                        ll r = A[i + offset + p] * rot % MOD;
                        A[i + offset] = l + r < MOD ? l + r : l + r - MOD;
                        A[i + offset + p] = l - r >= 0 ? l - r : l - r + MOD;
                    }
                    rot = rot * rate2[__lg((~s) & (-~s))] % MOD;
                }
                len++;
            }
            else
            {
                ll p = 1LL << (h - len - 2), rot = 1, imag = root[2];
                for (ll s = 0; s < (1LL << len); s++)
                {
                    ll rot2 = rot * rot % MOD;
                    ll rot3 = rot2 * rot % MOD;
                    ll offset = s << (h - len);
                    for (ll i = 0; i < p; i++)
                    {
                        ll mod2 = MOD * MOD; // 自动为 ll
                        ll a0 = A[i + offset];
                        ll a1 = A[i + offset + p] * rot % MOD;
                        ll a2 = A[i + offset + 2 * p] * rot2 % MOD;
                        ll a3 = A[i + offset + 3 * p] * rot3 % MOD;
                        ll a1na3imag = (a1 + mod2 - a3) % MOD * imag % MOD;
                        ll na2 = mod2 - a2;
                        A[i + offset] = (a0 + a2 + a1 + a3) % MOD;
                        A[i + offset + p] = (a0 + a2 + (2 * MOD - (a1 + a3))) % MOD;
                        A[i + offset + 2 * p] = (a0 + na2 + a1na3imag) % MOD;
                        A[i + offset + 3 * p] = (a0 + na2 + (MOD - a1na3imag)) % MOD;
                    }
                    rot = rot * rate3[__lg((~s) & (-~s))] % MOD;
                }
                len += 2;
            }
        }
    }
    else
    {
        ll inv_n = Inv(n);
        for (auto &x : A)
            x = x * inv_n % MOD;

        ll len = h;
        while (len)
        {
            if (len == 1)
            {
                ll p = 1LL << (h - len), irot = 1;
                for (ll s = 0; s < (1LL << (len - 1)); s++)
                {
                    ll offset = s << (h - len + 1);
                    for (ll i = 0; i < p; i++)
                    {
                        ll l = A[i + offset];
                        ll r = A[i + offset + p];
                        A[i + offset] = l + r < MOD ? l + r : l + r - MOD;
                        A[i + offset + p] = (l - r + MOD) * irot % MOD;
                    }
                    irot = irot * irate2[__lg((~s) & (-~s))] % MOD;
                }
                len--;
            }
            else
            {
                ll p = 1LL << (h - len), irot = 1, iimag = iroot[2];
                for (ll s = 0; s < (1LL << (len - 2)); s++)
                {
                    ll irot2 = irot * irot % MOD;
                    ll irot3 = irot2 * irot % MOD;
                    ll offset = s << (h - len + 2);
                    for (ll i = 0; i < p; i++)
                    {
                        ll a0 = A[i + offset];
                        ll a1 = A[i + offset + p];
                        ll a2 = A[i + offset + 2 * p];
                        ll a3 = A[i + offset + 3 * p];
                        ll x = (a2 - a3 + MOD) * iimag % MOD;
                        A[i + offset] = (a0 + a1 + a2 + a3) % MOD;
                        A[i + offset + p] = (a0 - a1 + x + MOD) % MOD * irot % MOD;
                        A[i + offset + 2 * p] = (a0 + a1 + 2 * MOD - a2 - a3) % MOD * irot2 % MOD;
                        A[i + offset + 3 * p] = (a0 - a1 - x + 2 * MOD) % MOD * irot3 % MOD;
                    }
                    irot = irot * irate3[__lg((~s) & (-~s))] % MOD;
                }
                len -= 2;
            }
        }
    }
}

void operator*=(vector<ll> &A, vector<ll> B)
{
    ll n = A.size(), m = B.size();
    if (!n || !m)
    {
        A.clear();
        return;
    }
    if (min(n, m) <= 64)
    {
        vector<ll> C(n + m - 1);
        for (ll i = 0; i < n; i++)
            for (ll j = 0; j < m; j++)
                C[i + j] = (C[i + j] + A[i] * B[j]) % MOD;
        A.swap(C);
        return;
    }
    ll cnt = 1;
    while (cnt < n + m - 1)
        cnt <<= 1;
    if (n + m - 3 <= cnt / 2)
    {
        ll al = A.back(), bl = B.back();
        A.pop_back();
        B.pop_back();
        vector<ll> a = A, b = B;
        A *= B; // 递归调用，会命中暴力或NTT分支
        A.resize(n + m - 1);
        A[n + m - 2] = al * bl % MOD;
        for (ll i = 0; i < n - 1; i++)
            A[i + m - 1] = (A[i + m - 1] + a[i] * bl) % MOD;
        for (ll i = 0; i < m - 1; i++)
            A[i + n - 1] = (A[i + n - 1] + b[i] * al) % MOD;
        return;
    }
    A.resize(cnt);
    B.resize(cnt);
    bool same = (A == B);
    ntt(A, cnt, 1);
    if (same)
        B = A;
    else
        ntt(B, cnt, 1);
    for (ll i = 0; i < cnt; i++)
        A[i] = A[i] * B[i] % MOD;
    ntt(A, cnt, -1);
    A.resize(n + m - 1);
}

void Init()
{
}
void solve()
{
    ll n, m;
    cin >> n >> m;
    vector<ll> a(n + 1), b(m + 1);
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
    Init();
    int _ = 1;
    //  cin >> _;
    while (_--)
        solve();
    return 0;
}