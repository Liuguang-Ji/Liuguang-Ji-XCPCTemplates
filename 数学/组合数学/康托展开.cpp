//模板https://www.luogu.com.cn/problem/P5367
//求一个排列在全排列中的排名（最小字典序（正序）排名为 0 ）
//树状数组或线段树优化的时间复杂度 O(nlogn)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 1e6 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

int n;
ll p[N], f[N];

struct BIT
{
    ll tr[N];
    ll lowbit(ll x)
    {
        return x & (-x);
    }
    void updata(int k, ll x)
    {
        for(int i = k; i <= n; i += lowbit(i))
            tr[i] += x;
    }
    ll getsum(int k)
    {
        ll ret = 0;
        for(int i = k; i > 0; i -= lowbit(i))
            ret += tr[i];
        return ret;
    }
}bit;
ll Cantor(int n)//返回排列 p 的排名，注意正序排名为 0
{
    for(int i = 1; i <= n; ++i)
        bit.updata(i, 1);
    ll ret = 0;
    for(int i = 1; i <= n; ++i)
    {
        ll sum = bit.getsum(p[i] - 1);
        ret = (ret + sum * f[n - i] % MOD) % MOD;
        bit.updata(p[i], -1);
    }
    return ret;
}
void Init()
{
    f[0] = 1;
    for(int i = 1; i <= 1e6; ++i)
        f[i] = f[i - 1] * i % MOD;
}
void solve()
{
    cin >> n;
    for(int i = 1; i <= n; ++i)
        cin >> p[i];
    ll ans = Cantor(n);
    cout << ans + 1 << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    Init();
    int _ = 1;
    //cin >> _;
    while(_--)
        solve();
    return 0;
}