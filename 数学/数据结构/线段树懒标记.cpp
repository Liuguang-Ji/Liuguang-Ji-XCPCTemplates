//https://www.luogu.com.cn/problem/P3372
//https://www.luogu.com.cn/problem/P3373
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 5e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

template <class T = ll>
struct SegmentTree
{
    struct LazyTag
    {
        T k = 1, x = 0;
        friend LazyTag operator + (const LazyTag & x, const LazyTag & y)
        {
            return {x.k * y.k, x.x * y.k + y.x};
        }
        void init() { k = 1, x = 0; }
    };
    struct Info
    {
        int s, e;
        T w;
        friend Info operator + (const Info & x, const Info & y)
        {
            return {x.s, y.e, x.w + y.w};
        }
        friend Info operator + (const Info & x, const LazyTag & y)
        {
            return {x.s, x.e, x.w * y.k + y.x * (x.e - x.s + 1)};
        }
    };

    vector<T> a;
    vector<Info> tr;
    vector<LazyTag> lz;
    SegmentTree(int n)
    {
        a.assign(n + 1, T());
        tr.assign(n << 2, Info());
        lz.assign(n << 2, LazyTag());
        build(1, n);
    }
    SegmentTree(vector<T> & _a) : a(_a)
    {
        int n = a.size() - 1;
        tr.assign(n << 2, Info());
        lz.assign(n << 2, LazyTag());
        build(1, n);
    }

    void update(int o, LazyTag x)
    {
        lz[o] = lz[o] + x;
        tr[o] = tr[o] + x;
    }
    void pushup(int o)
    {
        tr[o] = tr[o << 1] + tr[o << 1 | 1];
    }
    void pushdown(int o)
    {
        update(o << 1, lz[o]);
        update(o << 1 | 1, lz[o]);
        lz[o].init();
    }
    void build(int s, int e, int o = 1)
    {
        lz[o].init();
        if(s == e)
        {
            tr[o] = {s, e, a[s]};
            return;
        }
        int mid = s + e >> 1;
        build(s, mid, o << 1);
        build(mid + 1, e, o << 1 | 1);
        pushup(o);
    }
    void modify(int l, int r, LazyTag x, int o = 1)
    {
        if(tr[o].s >= l && tr[o].e <= r)
        {
            update(o, x);
            return;
        }
        pushdown(o);
        int mid = tr[o].s + tr[o].e >> 1;
        if(mid >= l)
            modify(l, r, x, o << 1);
        if(mid + 1 <= r)
            modify(l, r, x, o << 1 | 1);
        pushup(o);
    }
    Info query(int l, int r, int o = 1)
    {
        if(tr[o].s >= l && tr[o].e <= r)
            return tr[o];
        pushdown(o);
        int mid = tr[o].s + tr[o].e >> 1;
        if(mid < l)
            return query(l, r, o << 1 | 1);
        if(mid + 1 > r)
            return query(l, r, o << 1);
        return query(l, r, o << 1) + query(l, r, o << 1 | 1);
    }
};
void solve()
{
    ll n, q;
    cin >> n >> q;
    vector<ll> a(n + 1, 0);
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    SegmentTree<ll> T(a);
    while(q--)
    {
        ll op;
        cin >> op;
        if(op == 1)
        {
            ll l, r, x;
            cin >> l >> r >> x;
            T.modify(l, r, {1, x});
        }
        else
        {
            ll l, r;
            cin >> l >> r;
            cout << T.query(l, r).w << '\n';
        }
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
 //   cin >> _;
    while(_--)
        solve();
    return 0;
}