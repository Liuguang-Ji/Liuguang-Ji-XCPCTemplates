/*
LCA模板https://www.luogu.com.cn/problem/P3379
SC模板https://www.starrycoding.com/problem/92
但要注意两个输入方式完全不同 这里是 LG 方式
时间复杂度O(qlogn + n) -> 初始化O(n) + 每一次查询O(logn)
*/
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

vector<int> g[N];
vector<pii> qu[N];
bitset<N> vis;
ll ans[N];

struct DSU//路径压缩
{
    int n;
    vector<int> fa, sz;
    explicit DSU(int n) : n(n)
    {
        fa.assign(n + 1, 0);
        sz.assign(n + 1, 1);
        for (int i = 1; i <= n; i++)
            fa[i] = i;
    }
    void reset()
    {
        for(int i = 0; i <= n; ++i)
            fa[i] = i, sz[i] = 0;
    }
    int find(int x)
    {
        if(fa[x] == x)
            return x;
        return fa[x] = find(fa[x]);
    }
    void merge(int x, int y)
    {
        int dx = find(x);
        int dy = find(y);
        if(dx != dy)
        {
            sz[dy] += sz[dx];
            fa[dx] = dy;
        }
    }
    bool judge(int x, int y)
    {
        return find(x) == find(y);
    }
}dsu((int)5e5 + 1);
void tarjan(int x, int f)
{
    vis[x] = 1;
    for(const auto & p : g[x])
    {
        if(p == f)
            continue;
        tarjan(p, x);
        dsu.merge(p, x);
    }
    for(const auto [u, v] : qu[x])
        if(vis[v])
            ans[u] = dsu.find(v);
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
    for(int i = 1; i <= q; ++i)
    {
        int u, v;
        cin >> u >> v;
        qu[u].push_back({i, v});
        qu[v].push_back({i, u});
    }
    tarjan(s, 0);
    for(int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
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