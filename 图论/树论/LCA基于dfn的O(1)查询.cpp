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
   // Info gcd(Info x, Info y){ return {x.pos, __gcd(x.w, y.w)}; }

    int n, m = 23;
    vector<T> a;
    vector<vector<Info>> st;
    vector<int> lg;
    ST(){}
    ST(vector<T> _a) : a(_a)
    {
        n = a.size();
        a.resize(n + 1);
        lg.assign(n + 1, 0);
        st.assign(n + 1, vector<Info>(m + 1));
        lg[1] = 0;
        for(int i = 2; i <= n; ++i)
            lg[i] = lg[i >> 1] + 1;
        build();
    }
    void build()
    {
        for(int i = 1; i <= n; ++i)
            st[i][0] = {i, a[i]};
        for(int i = 1; i <= m; ++i)
            for(int j = 1; j + (1 << (i - 1)) <= n; ++j)
                st[j][i] = min(st[j][i - 1], st[j + (1ll << (i - 1))][i - 1]);
    }
    Info query(int l, int r)
    {
        int k = lg[r - l + 1];
        return min(st[l][k], st[r - (1 << k) + 1][k]);
    }
};

ST<int> st;
vector<int> g[N];
int dfn[N], idfn[N], fa[N], dep[N];
int idx;

void dfs(int x, int f)
{
    fa[x] = f;
    dfn[x] = ++idx, idfn[idx] = x;
    dep[x] = dep[f] + 1;
    for(const auto & p : g[x])
    {
        if(p == f)
            continue;
        dfs(p, x);
    }
}
int lca(int x, int y)
{
    if(x == y)
        return x;
    if(dfn[x] > dfn[y])
        swap(x, y);
    return fa[idfn[st.query(dfn[x] + 1, dfn[y]).pos]];
}
void solve()
{
    int n, q, s;
    cin >> n >> q >> s;
    for(int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(s, 0);
    vector<int> t(n + 1);
    for(int i = 1; i <= n; ++i)
        t[i] = dep[idfn[i]];
    ST<int> tmp(t);
    st = tmp;
    while(q--)
    {
        ll u, v;
        cin >> u >> v;
        cout << lca(u, v) << '\n';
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