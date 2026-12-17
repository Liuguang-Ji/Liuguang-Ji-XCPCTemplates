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

vector<int> g[N];
int col[N], cnt[N], ans[N];
int dep[N], fa[N], sz[N], son[N], diff = 0;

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
void add(int x, int f)
{
    if(cnt[col[x]] == 0)
        diff++;
    cnt[col[x]]++;
    for(const auto & p : g[x])
    {
        if(p == f)
            continue;
        add(p, x);
    }
}
void del(int x, int f)
{
    cnt[col[x]]--;
    if(cnt[col[x]] == 0)
        diff--;
    for(const auto & p : g[x])
    {
        if(p == f)
            continue;
        del(p, x);
    }
}
void dfs(int x, int f, int keep)
{
    for(const auto & p : g[x])
    {
        if(p == f || p == son[x])
            continue;
        dfs(p, x, 0);
    }
    if(son[x])
        dfs(son[x], x, 1);
    
    if(cnt[col[x]] == 0)
        diff++;
    cnt[col[x]]++;

    for(const auto & p : g[x])
    {
        if(p == f || p == son[x])
            continue;
        add(p, x);
    }
    ans[x] = diff;
    if(keep == 0)
        del(x, f);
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
    for(int i = 1; i <= n; ++i)
        cin >> col[i];
    dfs(1, 0);
    dfs(1, 0, 0);
    int q;
    cin >> q;
    while(q--)
    {
        int x;
        cin >> x;
        cout << ans[x] << '\n';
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