//https://www.luogu.com.cn/problem/P4245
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

const double eps = 1e-8;
// const int eps = 0;
using T = double;
constexpr T PI = 3.1415926535897932384l;
using cd = complex<T>;
const cd I_(0, 1);

void fft(vector<cd> &A, int n, int op)
{
    static vector<int> r;
    static vector<cd> wn;
    static int pre = 0;
    if((int)r.size() != n)
    {
        r.resize(n);
        for (int i = 0; i < n; i++)
            r[i] = (r[i / 2] / 2) | ((i % 2) ? n / 2 : 0);
        wn.resize(n + 1);
        for (int i = 0; i <= n; i++)
            wn[i] = exp(I_ * (2 * PI * i / n * op));
        pre = op;
    }
    else if(pre != op)
    {
        reverse(wn.begin(), wn.end());
        pre = op;
    }
    for (int i = 0; i < n; i++)
        if (i < r[i])
            swap(A[i], A[r[i]]);
    for(int i = 2; i <= n; i <<= 1)
    {
        int tmp = n / i;
        for(int j = 0; j < n; j += i)
        {
            for(int k = j; k < j + i / 2; k++)
            {
                cd w = wn[(k - j) * tmp];
                cd x = A[k], y = w * A[k + i / 2];
                A[k] = x + y;
                A[k + i / 2] = x - y;
            }
        }
    }
    if(op == -1)
        for(auto &x : A)
            x /= n;
}

ll mod;
const ll M = 1ll << 15;
void operator*=(vector<ll> &AA, vector<ll> BB)
{
    ll n = AA.size();
    ll m = BB.size();
    ll cnt = 1;
    while (cnt < n + m - 1)
        cnt *= 2;
    AA.resize(cnt), BB.resize(cnt);
    vector<cd> A(cnt), B(cnt), C(cnt), D(cnt);
    for (ll i = 0; i < cnt; i++)
    {
        A[i] = cd(AA[i] / M, AA[i] % M);
        C[i] = cd(BB[i] / M, BB[i] % M);
    }
    fft(A, cnt, 1);
    fft(C, cnt, 1);
    for (ll i = 1; i < cnt; i++)
        B[i] = conj(A[cnt - i]);
    B[0] = conj(A[0]);
    for (ll i = 1; i < cnt; i++)
        D[i] = conj(C[cnt - i]);
    D[0] = conj(C[0]);
    for (ll i = 0; i < cnt; i++)
    {
        cd aa = (A[i] + B[i]) * cd(0.5, 0), bb = (A[i] - B[i]) * cd(0, -0.5);
        cd cc = (C[i] + D[i]) * cd(0.5, 0), dd = (C[i] - D[i]) * cd(0, -0.5);
        A[i] = aa * cc + cd(0, 1) * (aa * dd + bb * cc), B[i] = bb * dd;
    }
    fft(A, cnt, -1);
    fft(B, cnt, -1);
    AA.resize(n + m - 1);
    for (ll i = 0; i < n + m - 1; i++)
    {
        ll aa = (ll)(A[i].real() + 0.5) % mod;
        ll bb = (ll)(A[i].imag() + 0.5) % mod;
        ll cc = (ll)(B[i].real() + 0.5) % mod;
        AA[i] = ((aa * M * M + bb * M + cc) % mod + mod) % mod;
    }
}
void solve()
{
    ll n, m;
    cin >> n >> m >> mod;
    vector<ll> a(n + 1), b(m + 1);
    for(int i = 0; i <= n; ++i)
        cin >> a[i];
    for(int i = 0; i <= m; ++i)
        cin >> b[i];
    a *= b;
    for(int i = 0; i <= n + m; ++i)
        cout << a[i] << " ";
    cout << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    int _ = 1;
   // cin >> _;
    while(_--)
        solve();
    return 0;
}