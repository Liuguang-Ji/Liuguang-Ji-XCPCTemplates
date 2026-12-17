// https://www.luogu.com.cn/problem/P3811
// https://www.luogu.com.cn/problem/U632759
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 5e6 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll p, B1, B2;
ll inv[N];
ll pre[N], suf[N];

struct frac
{
    ll a, b;
    frac(int a = 0, int b = 0) : a(a), b(b) {}
} s[N];

void Init()
{
    B1 = pow(p, 1.0 / 3);
    B2 = B1 * B1;
    inv[1] = 1;
    for (int i = 2; i <= p / B1; i++)
        inv[i] = (p - p / i) * inv[p % i] % p;
    s[0] = frac(0, 1);
    s[B2] = frac(1, 1);
    pre[B2] = suf[B2] = B2;
    for (int i = 2; i <= B1; i++)
    { 
        for (int j = 1; j < i; j++)
        {
            int pos = j * B2 / i;
            if (pre[pos])
                continue;
            pre[pos] = suf[pos] = pos;
            s[pos] = frac(j, i);
        }
    }
    for (int i = 1; i <= B2; i++)
        if (!pre[i])
            pre[i] = pre[i - 1];
    for (int i = B2; i; i--)
        if (!suf[i])
            suf[i] = suf[i + 1];
}

int calc(int T, frac x)
{
    ll pos = T * x.b;
    if (abs(pos - p * x.a) > p / B1)
        return -1;
    pos %= p;
    if (pos <= p / B1)
        return x.b * inv[pos] % p;
    return p - x.b * inv[p - pos] % p;
}
int Getinv(int x)
{
    if (x <= p / B1)
        return inv[x];
    ll pos = x * B2 / p, res = calc(x, s[pre[pos]]);
    if (res == -1)
        res = calc(x, s[suf[pos]]);
    return res;
}
int solve()
{
    ll n;
    cin >> n >> p;
    Init();
    for(int i = 1; i <= n; ++i)
        cout << Getinv(i) << '\n';
    return 0;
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