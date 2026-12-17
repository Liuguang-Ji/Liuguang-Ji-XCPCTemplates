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

const int M = 21, lg = 20;
vector<int> g[N];
int dep[N], st[N][M], fa[N];

void dfs(int x, int f)
{
    fa[x] = f;
    dep[x] = dep[f] + 1;
    for(const auto & p : g[x])
    {
        if(p == f)
            continue;
        dfs(p, x);
    }
}
int kthfa(int x, int k)
{
    if(dep[x] <= k)
        return 0;
    for(int i = lg; i >= 0; --i)
        if((k >> i) & 1)
            x = st[x][i];
    return x;
}
int lca(int x, int y)//返回 x 和 y 最近公共祖先的函数
{
	if(dep[x] < dep[y])
 		swap(x, y);
	for(int i = lg; i >= 0; --i)
		if (dep[st[x][i]] >= dep[y])
			x = st[x][i];
	if(x == y)
		return x;
	for(int i = lg; i >= 0; --i)
		if(st[x][i] != st[y][i])
			x = st[x][i], y = st[y][i];
	return st[x][0];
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
    for(int i = 1; i <= n; ++i)
        st[i][0] = fa[i];
    for(int i = 1; i <= lg; ++i)
        for(int j = 1; j <= n; ++j)
            st[j][i] = st[st[j][i - 1]][i - 1];
    while(q--)
    {
        int u, v;
        cin >> u >> v;
        cout << lca(u, v) << '\n';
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