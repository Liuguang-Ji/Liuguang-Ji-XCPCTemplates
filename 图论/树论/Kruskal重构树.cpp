//https://www.luogu.com.cn/problem/P2245
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 3e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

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
};
struct edge
{
    int u, v;
    ll w;
    bool operator < (edge & x)
    {
        return w < x.w;
    }
}e[N];

vector<ll> g[N];
int idx;
const int M = 30, lg = 28;
int dep[N], st[N][M], fa[N], sz[N];
ll a[N];
bitset<N> vis;

void dfs(int x, int f)
{
    vis[x] = 1;
    fa[x] = f;
    dep[x] = dep[f] + 1;
    for(const auto & p : g[x])
    {
        if(p == f)
            continue;
        dfs(p, x);
        sz[x] += sz[p];
    }
    if(sz[x] == 0)
        sz[x] = 1;
}
int kthfa(int x, int k)
{
    if(dep[x] <= k)
        return 0;
    for(int i = lg; i >= 0; --i)
    {
        if((k >> i) & 1)
            x = st[x][i];
    }
    return x;
}
int lca(int x, int y)//返回 x 和 y 最近公共祖先的函数
{
	if (dep[x] < dep[y])//保证 x 比 y 深
 		swap(x, y);
	for (int i = lg; i >= 0; --i)//倍增的寻找 x 的父节点链中和 y 深度相同的
	{
		if (dep[st[x][i]] >= dep[y])
			x = st[x][i];
	}
	if (x == y)//两种情况 1.重合即最近公共祖先为 y
		return x;
	for (int i = lg; i >= 0; --i)//2.不重合则再用倍增往上寻找
	{
		if (st[x][i] != st[y][i])
			x = st[x][i], y = st[y][i];
	}
	return st[x][0];
}
void Kruskal(int n, int m, DSU & dsu)
{
    sort(e + 1, e + m + 1);
    idx = n;
    for(int i = 1; i <= m; ++i)
    {
        auto [u, v, w] = e[i];
        if(dsu.judge(u, v) == 0)
        {
            int du = dsu.find(u);
            int dv = dsu.find(v);
            ++idx;
            a[idx] = w;
            dsu.merge(du, idx);
            dsu.merge(dv, idx);
            g[du].push_back(idx);
            g[dv].push_back(idx);
            g[idx].push_back(du);
            g[idx].push_back(dv);
        }
    }
}
void solve()
{
    int n, m;
    cin >> n >> m;
    for(int i = 1; i <= m; ++i)
        cin >> e[i].u >> e[i].v >> e[i].w;
    DSU dsu(2 * n);
    Kruskal(n, m, dsu);
    for(int i = 1; i <= idx; ++i)
    {
        if(vis[i])
            continue;
        int k = dsu.find(i);
        dfs(k, 0);
    }
    for(int i = 1; i <= idx; ++i)
        st[i][0] = fa[i];
    for(int i = 1; i <= lg; ++i)
        for(int j = 1; j <= idx; ++j)
            st[j][i] = st[st[j][i - 1]][i - 1];
    int q;
    cin >> q;
    while(q--)
    {
        ll x, y;
        cin >> x >> y;
        if(dsu.judge(x, y))
            cout << a[lca(x, y)] << '\n';
        else
            cout << "impossible\n";
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
   // cin >> _;
    while(_--)
        solve();
    return 0;
}