//https://www.luogu.com.cn/problem/P2731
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

vector<pii> g[N];
bitset<N> vis;

// 返回图中欧拉路径的起点
// 若存在欧拉回路返回第一个非孤立节点，只有欧拉路径返回起点，没有欧拉路径返回 -1
int EulerPathSt(int n)
{
    int st = 0, ed = 0, p = 0;
    for (int i = 1; i <= n; ++i)
    {
        if(g[i].size() > 0 && p == 0)
            p = i;
        if(g[i].size() & 1)
        {
            if(st == 0)
                st = i;
            else if(ed == 0)
                ed = i;
            else
                return -1;
        }
    }
    if(st == 0)
        st = p;
    return st;
}

// Hierholzers算法获取欧拉路径
void Eulerdfs(int u, vector<int> & path)
{
    while(!g[u].empty())
    {
        auto [v, id] = g[u].back();
        g[u].pop_back();
        if(vis[id])
            continue;
        vis[id] = 1;
        Eulerdfs(v, path);
    }
    path.push_back(u);
}

void solve()
{
    ll n = 500;
    ll m;
    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        ll u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    for(int i = 1; i <= n; ++i)
        sort(g[i].begin(), g[i].end(), greater<pii>());
    vector<int> path;
    int st = EulerPathSt(n);
    if(st == -1)
    {
        cout << "No\n";
        return;
    }
    Eulerdfs(st, path);
    reverse(path.begin(), path.end());// 记得要翻转
    for (const auto & p : path)
        cout << p << '\n';
    cout << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    while (_--)
        solve();
    return 0;
}