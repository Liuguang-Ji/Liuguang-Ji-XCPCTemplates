//LG模板https://www.luogu.com.cn/problem/P4779
//SC模板https://www.starrycoding.com/problem/70
//注意不同 OJ 输出不同 时间复杂度 O(mlogm)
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

int n, m;
ll dis[N];
bitset<N> vis;
vector<pll> g[N];

void dijkstra(int n, int st)
{
    for(int i = 0; i <= n; ++i)
        dis[i] = INF;
    vis.reset();
    dis[st] = 0;

    priority_queue<pll, vector<pll>, greater<pll> > pq;
    pq.push({0, st});
    while(!pq.empty())
    {
        auto [d, x] = pq.top();
        pq.pop();
        if(vis[x])
            continue;
        vis[x] = 1;
        for(const auto & [w, nx] : g[x])
        {
            if(!vis[nx] && dis[nx] > dis[x] + w)
            {
                dis[nx] = dis[x] + w;
                pq.push({dis[nx], nx});
            }
        }
    }
}
int main()
{
    ll st;
    cin >> n >> m >> st;
    for(int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({w, v});
    }
    dijkstra(n, st);
    for(int i = 1; i <= n; ++i)
        cout << dis[i] << ' ';
}