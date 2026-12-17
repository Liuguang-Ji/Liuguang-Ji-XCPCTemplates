// https://www.luogu.com.cn/problem/P3384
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

ll P;
ll a[N];

template <class T>
struct SegmentTree
{
    struct LazyTag
    {
        T k = 1, x = 0;
        friend LazyTag operator + (const LazyTag & x, LazyTag & y)
        {
            return {x.k * y.k % P, (x.x * y.k % P + y.x) % P};
        }
        void init() { k = 1, x = 0; }
    };
    struct node
    {
        int s, e;
        T w;
        friend node operator + (const node &x, const node &y)
        {
            return {x.s, y.e, (x.w + y.w) % P};
        }
        friend node operator + (const node &x, const LazyTag &y)
        {
            return {x.s, x.e, (x.w * y.k % P + y.x * (x.e - x.s + 1) % P) % P};
        }
    };
    vector<node> tr;
    vector<T> a;
    vector<LazyTag> lz;

    SegmentTree(vector<T> &a) : a(a)
    {
        int n = a.size();
        tr.resize(n << 2);
        lz.resize(n << 2);
        build(1, n);
    }
    SegmentTree(int n)
    {
        tr.resize(n << 2);
        a.resize(n + 1);
        lz.resize(n << 2);
        build(1, n);
    }
    void updata(int o, LazyTag x)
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
        updata(o << 1, lz[o]);
        updata(o << 1 | 1, lz[o]);
        lz[o].init();
    }
    void build(int s, int e, int o = 1)
    {
        lz[o].init();
        if (s == e)
        {
            tr[o].s = s;
            tr[o].e = e;
            tr[o].w = a[tr[o].s];
            return;
        }
        int mid = s + e >> 1;
        build(s, mid, o << 1);
        build(mid + 1, e, o << 1 | 1);
        pushup(o);
    }
    void modify(int l, int r, LazyTag x, int o = 1)
    {
        if (tr[o].s >= l && tr[o].e <= r)
        {
            updata(o, x);
            return;
        }
        pushdown(o);
        int mid = tr[o].s + tr[o].e >> 1;
        if (mid >= l)
            modify(l, r, x, o << 1);
        if (mid + 1 <= r)
            modify(l, r, x, o << 1 | 1);

        pushup(o);
    }
    node query(int l, int r, int o = 1)
    {
        if (tr[o].s >= l && tr[o].e <= r)
            return tr[o];
        pushdown(o);
        int mid = tr[o].s + tr[o].e >> 1;
        if (mid < l)
            return query(l, r, o << 1 | 1);
        if (mid + 1 > r)
            return query(l, r, o << 1);
        return query(l, r, o << 1) + query(l, r, o << 1 | 1);
    }
};

vector<ll> g[N];
ll dep[N], fa[N], sz[N], son[N], top[N], dfn[N], idfn[N];
ll idx = 0;

void dfs(int x, int f)
{
    fa[x] = f, sz[x] = 1;
    dep[x] = dep[f] + 1;
    for(const auto & p : g[x])
    {
        if(p == f)
            continue;
        dfs(p, x);
        sz[x] += sz[p];
        if(sz[p] > sz[son[x]])
            son[x] = p;
    }
}
void dfs(int x, int f, int tp)
{
    top[x] = tp;
    dfn[x] = ++idx;
    idfn[idx] = x;
    if(son[x])
        dfs(son[x], x, tp);
    for(const auto & p : g[x])
    {
        if(p == f || p == son[x])
            continue;
        dfs(p, x, p);
    }
}
int lca(int x, int y)
{
    while(top[x] != top[y])
    {
        if(dep[top[x]] < dep[top[y]])
            swap(x, y);
        x = fa[top[x]];
    }
    if(dep[x] < dep[y])
        swap(x, y);
    return y;
}
void solve()
{
    ll n, q, s;
    cin >> n >> q >> s >> P;
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    for(int i = 1; i < n; ++i)
    {
        ll u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(s, 0);
    dfs(s, 0, s);
    SegmentTree<ll> tr(n);
    for(int i = 1; i <= n; ++i)
        tr.modify(dfn[i], dfn[i], {1, a[i]});
    while(q--)
    {
        ll op;
        cin >> op;
        if(op == 1)
        {
            ll x, y, z;
            cin >> x >> y >> z;
            z %= P;
            while(top[x] != top[y])
            {
                if(dep[top[x]] < dep[top[y]])
                    swap(x, y);
                tr.modify(dfn[top[x]], dfn[x], {1, z});
                x = fa[top[x]];
            }
            if(dep[x] < dep[y])
                swap(x, y);
            tr.modify(dfn[y], dfn[x], {1, z});
        }
        else if(op == 2)
        {
            ll x, y;
            cin >> x >> y;
            ll ret = 0;
            while(top[x] != top[y])
            {
                if(dep[top[x]] < dep[top[y]])
                    swap(x, y);
                ret = (ret + tr.query(dfn[top[x]], dfn[x]).w) % P;
                x = fa[top[x]];
            }
            if(dep[x] < dep[y])
                swap(x, y);
            ret = (ret + tr.query(dfn[y], dfn[x]).w) % P;
            cout << ret << '\n';
        }
        else if(op == 3)
        {
            ll x, y, z;
            cin >> x >> z;
            z %= P;
            tr.modify(dfn[x], dfn[x] + sz[x] - 1, {1, z});
        }
        else
        {
            ll x;
            cin >> x;
            cout << tr.query(dfn[x], dfn[x] + sz[x] - 1).w << '\n';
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