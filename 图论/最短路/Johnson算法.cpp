//LG模板https://www.luogu.com.cn/problem/P5905
//SC模板https://www.starrycoding.com/problem/100
//注意不同 OJ 输出不同 时间复杂度 O(nmlogm)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 3e3 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

int n, m;
ll dis[N][N], h[N];
vector<pll> g[N];

void Init()
{

}
bool SPFA(int st)//返回是否有负环
{
    for(int i = 1; i <= n; ++i)
        h[i] = INF;
    h[st] = 0;
    queue<int> q;
    bitset<N> inq;
    vector<ll> cnt(n + 1, 0);
    q.push(st), inq[st] = 1;
    while(q.size())
    {
        int x = q.front();
        q.pop(), inq[x] = 0;
        for(const auto & [w, y] : g[x])
        {
            if(h[x] + w < h[y])
            {
                if(++cnt[y] > n)
                    return 1;
                h[y] = h[x] + w;
                if(inq[y])
                    continue;
                q.push(y), inq[y] = 1;
            }
        }
    }
    return 0;
}
void dijkstra(int st, ll dis[])
{
    for(int i = 1; i <= n; ++i)
        dis[i] = INF;
    bitset<N> vis;
    dis[st] = 0;

    priority_queue<pii, vector<pii>, greater<pii> > pq;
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
bool Johnson()
{
    for(int i = 1; i <= n; ++i)
        g[0].push_back({0, i});
    if(SPFA(0))
        return 1;
    for(int x = 1; x <= n; ++x)
        for(auto & [w, y] : g[x])
            w += h[x] - h[y];
    for(int i = 1; i <= n; ++i)
        dijkstra(i, dis[i]);
    for(int i = 1; i <= n; ++i)
        for(int j = 1; j <= n; ++j)
            dis[i][j] -= h[i] - h[j];
    return 0;
}
void solve()
{
    cin >> n >> m;
    for(int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({w, v});
    }
    if(Johnson())
        cout << "starrycoding" << '\n';
    else
    {
        int q;
        cin >> q;
        while(q--)
        {
            int x, y;
            cin >> x >> y;
            if(dis[x][y] > INF / 2)
                cout << "noway";
            else
                cout << dis[x][y] << '\n';
        }
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    Init();
    int _ = 1;
//    cin >> _;
    while(_--)
        solve();
    return 0;
}