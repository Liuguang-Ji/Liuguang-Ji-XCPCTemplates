//SC模板https://www.starrycoding.com/problem/108
//LG模板https://www.luogu.com.cn/problem/P3386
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
int n, m, k;
int a[N], vis[N], dfn;

void Init()
{
}
bool dfs(int x)
{
    for(const auto & y : g[x])
    {
        if(vis[y] == dfn)
            continue;
        vis[y] = dfn;
        if(!a[y] || dfs(a[y]))
            return true;
    }
    return false;
}
void solve()
{
    cin >> n >> m >> k;
    for(int i = 1; i <= k; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    ll ans = 0;
    for(int i = 1; i <= n; ++i)
        dfn++, ans += dfs(i);
    cout << ans << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    Init();
    int _ = 1;
    cin >> _;
    while(_--)
        solve();
    return 0;
}