//https://www.luogu.com.cn/problem/P3374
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

template<class T = ll>
struct SegmentTree
{
    struct Info
    {
        int s, e;
        T w;
        friend Info operator + (const Info & x, const Info & y)
        {
            return {x.s, y.e, x.w + y.w};
        }
    };

    vector<T> a;
    vector<Info> tr;
    SegmentTree(vector<T> & a) : a(a)
    {
        int n = a.size() - 1;
        tr.assign(n << 2, Info());
        build(1, n);
    }
    SegmentTree(int n)
    {
        tr.assign(n << 2, Info());
        a.assign(n + 1, T());
        build(1, n);
    }
    
    void update(int o, T x)
    {
        tr[o].w += x;
    }
    void pushup(int o)
    {
        tr[o] = tr[o << 1] + tr[o << 1 | 1];
    }
    void build(int s, int e, int o = 1)
    {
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
    void modify(int p, T x, int o = 1)
    {
        if(tr[o].s == p && tr[o].e == p)
        {
            update(o, x);
            return;
        }
        int mid = tr[o].s + tr[o].e >> 1;
        if(mid >= p)
            modify(p, x, o << 1);
        else
            modify(p, x, o << 1 | 1);
        pushup(o);
    }
    Info query(int l, int r, int o = 1)
    {
        if(tr[o].s >= l && tr[o].e <= r)
            return tr[o];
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
            ll p, x;
            cin >> p >> x;
            T.modify(p, x);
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