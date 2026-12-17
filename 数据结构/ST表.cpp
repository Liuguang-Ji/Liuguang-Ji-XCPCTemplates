/*
开辟 O(nlogn) 的空间实现在 O(nlogn) 的初始化下(gcd是O(n(logn)^2))，
O(1)复杂度的任意区间查询 最值，gcd 以及任意具有自作用不变性的二元运算，即f(a, a) = a的运算

https://www.luogu.com.cn/problem/P3865（仅查询最大值）
https://www.luogu.com.cn/problem/P2880 (查询最大减最小)
https://www.luogu.com.cn/problem/P1890 （查询区间gcd）
https://www.starrycoding.com/problem/252

T组样例，每次给定一个n元数组，q次查询不同区间[l, r]的最值和gcd
暴力算 时间复杂度是O(Tqn + Tqnlogn)(前一部分是最值，后一部分是gcd)
使用ST表 时间复杂度是O(Tnlogn + Tn(logn)^2 + Tq)(前两部分初始化，后一部分查询)
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

template<class T>
struct ST
{
    struct Info
    {
        int pos;
        T w;
    };
    Info max(Info x, Info y) { return (x.w > y.w ? x : y); }
    Info min(Info x, Info y) { return (x.w < y.w ? x : y); }
    Info gcd(Info x, Info y) { return {x.pos, __gcd(x.w, y.w)}; }

    int n, m = 23;

    vector<T> a;
    vector<vector<Info>> stmx, stmn, stgcd;
    vector<int> lg;
    ST(){}
    ST(vector<T> _a) : a(_a)
    {
        n = a.size();
        a.resize(n + 1);
        lg.assign(n + 1, 0);
        stmx.assign(n + 1, vector<Info>(m + 1));
        stmn.assign(n + 1, vector<Info>(m + 1));
        stgcd.assign(n + 1, vector<Info>(m + 1));
        lg[1] = 0;
        for(int i = 2; i <= n; ++i)
            lg[i] = lg[i >> 1] + 1;
        build();
    }
    void build()
    {
        for(int i = 1; i <= n; ++i)
            stmx[i][0] = stmn[i][0] = stgcd[i][0] = {i, a[i]};
        for(int i = 1; i <= m; ++i)
        {
            for(int j = 1; j + (1 << (i - 1)) <= n; ++j)
            {
                stmx[j][i] = max(stmx[j][i - 1], stmx[j + (1ll << (i - 1))][i - 1]);
                stmn[j][i] = min(stmn[j][i - 1], stmn[j + (1ll << (i - 1))][i - 1]);
                stgcd[j][i] = gcd(stgcd[j][i - 1], stgcd[j + (1ll << (i - 1))][i - 1]);
            }
        }
    }
    Info queryMax(int l, int r)
    {
        int k = lg[r - l + 1];
        return max(stmx[l][k], stmx[r - (1 << k) + 1][k]);
    }
    Info queryMin(int l, int r)
    {
        int k = lg[r - l + 1];
        return min(stmn[l][k], stmn[r - (1 << k) + 1][k]);
    }
    Info querygcd(int l, int r)
    {
        int k = lg[r - l + 1];
        return gcd(stgcd[l][k], stgcd[r - (1 << k) + 1][k]);
    }
};
void solve()
{
    ll n, q;
    cin >> n >> q;
    vector<ll> a(n + 1);
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    ST<ll> st(a);
    while(q--)
    {
        ll l, r;
        cin >> l >> r;
        cout << st.queryMax(l, r).w - st.queryMin(l, r).w << '\n';
        //cout << st.queryMax(l, r) << '\n';
        //cout << st.querygcd(l, r).w << '\n';
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    //cin >> _;
    while(_--)
        solve();
    return 0;
}