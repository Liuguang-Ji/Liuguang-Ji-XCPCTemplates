// https://www.luogu.com.cn/problem/P1989
// 注意需要题目是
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
pii edge[N];
int deg[N];

ll getans(int n)
{
    ll ret = 0;
    for(int i = 1; i <= n; ++i)
    {
        vector<bool> vis(n + 1);
        for(const auto & p : g[i])
            vis[p] = 1;
        for(const auto & u : g[i])
            for(const auto & v : g[u])
                if(vis[v])
                    ret++;
    }
    return ret;
}
void solve()
{
    int n, m;
    cin >> n >> m;
    for(int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        edge[i] = {u, v};
        deg[u]++, deg[v]++;
    }
    for(int i = 1; i <= m; ++i)
    {
        auto [u, v] = edge[i];
        if(deg[u] > deg[v] || deg[u] == deg[v] && u > v)
            swap(u, v);
        g[u].push_back(v);
    }
    ll ans = getans(n);
    cout << ans << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    int _ = 1;
  //  cin >> _;
    while(_--)
        solve();
    return 0;
}