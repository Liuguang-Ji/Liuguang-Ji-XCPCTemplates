//模板https://www.starrycoding.com/problem/97
//时间复杂度 O(nm)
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

ll m, n;
vector<pll> g[N];
//由于这个算法的特殊性，可以不开邻接表而只开边集数组，写起来方便一点
ll dis[N];

bool Bellman_Ford(int st)//返回是否有负环
{
    memset(dis, 0x3f, sizeof(dis));
    dis[st] = 0;
    bool cir = 0;
    for(int i = 1; i < n; ++i)
    {
        cir = 0;
        for(int j = 1; j <= n; ++j)
            for(const auto & [w, v] : g[j])
                if(w + dis[j] < dis[v])
                    dis[v] = w + dis[j], cir = 1;
    }
    return cir;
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
    if(Bellman_Ford(1))
        cout << -1 << '\n';
    else
    {
        for(int i = 1; i <= n; ++i)
            cout << dis[i] << " ";
        cout << '\n';
    }
        
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
//    cin >> _;
    while(_--)
        solve();
    return 0;
}