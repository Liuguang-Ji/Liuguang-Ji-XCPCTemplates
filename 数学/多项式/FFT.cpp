// https://www.luogu.com.cn/problem/P3803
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
vector<cd> operator * (vector<cd> A, vector<cd> B)
{
    int n = A.size(), m = B.size(), cnt = 1;
    while (cnt < n + m - 1)
        cnt <<= 1;
    A.resize(cnt), B.resize(cnt);
    vector<cd> C(cnt);
    fft(A, cnt, 1);
    fft(B, cnt, 1);
    for (int i = 0; i < cnt; i++)
        C[i] = A[i] * B[i];
    fft(C, cnt, -1);
    C.resize(n + m - 1);
    return C;
}

void solve()
{
    ll n, m;
    cin >> n >> m;
    vector<cd> a(n + 1), b(m + 1);
    for(int i = 0; i <= n; ++i)
    {
        ll x;
        cin >> x;
        a[i] = {x, 0};
    }
    for(int i = 0; i <= m; ++i)
    {
        ll x;
        cin >> x;
        b[i] = {x, 0};
    }
    vector<cd> c = a * b;
    for(int i = 0; i <= n + m; ++i)
        cout << llround(c[i].real()) << " ";
    cout << '\n';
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