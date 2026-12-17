// https://www.luogu.com.cn/problem/P3803
// https://atcoder.jp/contests/practice2/tasks/practice2_f
// https://judge.yosupo.jp/problem/convolution_mod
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

void ntt(vector<ll> &A, int n, int op)
{
    static vector<ll> r, g(1, 1);
    if (r.size() != n)
    {
        r.resize(n);
        for (int i = 0; i < n; i++)
            r[i] = (r[i / 2] / 2) | ((i % 2) ? n / 2 : 0);
    }
    for (int i = 0; i < n; i++)
        if (i < r[i])
            swap(A[i], A[r[i]]);
    if (g.size() < n / 2 + 1)
        g.resize(n / 2 + 1);
    for (int i = 2; i <= n; i <<= 1)
    {
        g[1] = fpow(op == 1 ? G : Gi, (MOD - 1) / i);
        for (int j = 2; j < i / 2; j++)
            g[j] = g[j - 1] * g[1] % MOD;
        for (int j = 0; j < n; j += i)
        {
            for (int k = j; k < j + i / 2; k++)
            {
                ll x = A[k], y = g[k - j] * A[k + i / 2] % MOD;
                A[k] = (x + y);
                if (A[k] >= MOD)
                    A[k] -= MOD;
                A[k + i / 2] = (x - y + MOD);
                if (A[k + i / 2] >= MOD)
                    A[k + i / 2] -= MOD;
            }
        }
    }
    if (op == -1)
        for (auto &x : A)
            x = x * Inv(n) % MOD;
}
vector<ll> operator * (vector<ll> A, vector<ll> B)
{
    int n = A.size(), m = B.size(), cnt = 1;
    while (cnt < n + m - 1)
        cnt <<= 1;
    A.resize(cnt), B.resize(cnt);
    vector<ll> C(cnt);
    ntt(A, cnt, 1);
    ntt(B, cnt, 1);
    for (int i = 0; i < cnt; i++)
        C[i] = A[i] * B[i] % MOD;
    ntt(C, cnt, -1);
    C.resize(n + m - 1);
    return C;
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
    vector<ll> c = a * b;
    for (int i = 0; i <= n + m; ++i)
        cout << c[i] << " ";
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