//模板https://www.luogu.com.cn/problem/U72177
//给定一个 n 元排列，求其序号加上给定值 m 后的排列
//逆康托可以用线段树(O(nlogn))，或者 二分 + 树状数组(O(n(logn)^2))
//由于同时需要正逆操作，正康托也就使用线段树处理了
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 1e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll n, m;
ll p[N], pp[N], a[N];

struct SegmentTree
{
    ll tr[N << 2];
    void pushup(int o)
    {
        tr[o] = tr[o << 1] + tr[o << 1 | 1];
    }
    void build(int s = 1, int e = n, int o = 1)
    {
        if(s == e)
        {
            tr[o] = 1;
            return;
        }
        int mid = s + e >> 1;
        build(s, mid, o << 1);
        build(mid + 1, e, o << 1 | 1);
        pushup(o);
    }
    void modify(int k, ll x, int s = 1, int e = n, int o = 1)//线段树单点修改
    {
        if(s == e)
        {
            tr[o] += x;
            return;
        }
        int mid = s + e >> 1;
        if(mid >= k)
            modify(k, x, s, mid, o << 1);
        else
            modify(k, x, mid + 1, e, o << 1 | 1);
        pushup(o);
    }
    ll query(int l, int r, int s = 1, int e = n, int o = 1)
    {
        if(l > r)
            return 0;
        if(l <= s && r >= e)
            return tr[o];
        int mid = s + e >> 1;
        ll ret = 0;
        if(mid >= l)
            ret += query(l, r, s, mid, o << 1);
        if(mid + 1 <= r)
            ret += query(l, r, mid + 1, e, o << 1 | 1);
        return ret;
    }
    ll getidx(int k, int s = 1, int e = n, int o = 1)
    {
        if(s == e)
        {
            tr[o] = 0;
            return s;
        }
        int mid = s + e >> 1;
        int ret = 0;
        if(tr[o << 1] >= k)
            ret = getidx(k, s, mid, o << 1);
        else
            ret = getidx(k - tr[o << 1], mid + 1, e, o << 1 | 1);
        pushup(o);
        return ret;
    }
}sgt;
void Cantor(ll n)
{
    sgt.build();
    for(int i = 1; i <= n; ++i)
    {
        a[i] = sgt.query(1, p[i] - 1);
        sgt.modify(p[i], -1);
    }
}
void InCantor(ll n, ll m)
{
    a[n] += m;
    for(int i = n; i > 1; --i)
    {
        a[i - 1] += a[i] / (n - i + 1);
        a[i] = a[i] % (n - i + 1);
    }
    sgt.build();
    for(int i = 1; i <= n; ++i)
        pp[i] = sgt.getidx(a[i] + 1);
}
void solve()
{
    cin >> n >> m;
    for(int i = 1; i <= n; ++i)
        cin >> p[i];
    Cantor(n);
    InCantor(n, m);
    for(int i = 1; i <= n; ++i)
        cout << pp[i] << ' ';
    cout << '\n';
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