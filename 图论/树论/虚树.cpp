//https://codeforces.com/problemset/problem/613/D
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

vector<int> g[N], vg[N];
int dep[N], fa[N], sz[N], son[N], top[N], dfn[N], idfn[N], a[N], les[N], dp[N];
int idx;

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
void VirtualTree(vector<int> & point)
{
    int k = point.size();
    sort(point.begin(), point.end(), [](const int & x, const int & y)
    {
        return dfn[x] < dfn[y];
    });
    for(int i = 0; i < k - 1; ++i)
    {
        int u = lca(point[i], point[i + 1]);
        point.push_back(u);
    }
    sort(point.begin(), point.end(), [](const int & x, const int & y)
    {
        return dfn[x] < dfn[y];
    });
    point.erase(unique(point.begin(), point.end()), point.end());
    for(int i = 0; i < point.size() - 1; ++i)
    {
        int u = lca(point[i], point[i + 1]);
        vg[u].push_back(point[i + 1]);
        vg[point[i + 1]].push_back(u);
    }
}
void dfs2(int x, int f, bool & flag)
{
    for(const auto & p : vg[x])
    {
        if(p == f)
            continue;
        dfs2(p, x, flag);
        if(a[p] == 1 && a[x] == 1 && fa[p] == x)
            flag = 1;
        les[x] += les[p];
        dp[x] += dp[p];
    }
    if(a[x] == 1)
    {
        dp[x] += les[x];
        les[x] = 1;
    }
    else
    {
        if(les[x] > 1)
            dp[x]++, les[x] = 0;
    }
}
void solve()
{
    int n;
    cin >> n;
    for(int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    dfs(1, 0, 1);
    int q;
    cin >> q;
    while(q--)
    {
        int k;
        cin >> k;
        vector<int> point(k);
        for(int i = 0; i < k; ++i)
        {
            cin >> point[i];
            a[point[i]] = 1;
        }
        VirtualTree(point);
        int root = point[0];
        bool flag = 0;
        dfs2(root, 0, flag);
        if(flag)
            cout << -1 << '\n';
        else
            cout << dp[root] << '\n';
        for(const auto & p : point)
            vg[p].clear(), a[p] = dp[p] = les[p] = 0;
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
  //  cin >> _;
    while(_--)
        solve();
    return 0;
}