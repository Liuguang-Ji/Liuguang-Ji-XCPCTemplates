//https://www.luogu.com.cn/problem/P3388
//https://www.starrycoding.com/problem/94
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

vector<pll> g[N];
ll dfn[N], low[N];
ll idx;
vector<ll> cut;
vector<int> bridge;

void tarjan(ll x, ll f)
{
    ll cnt = 0;
    dfn[x] = low[x] = ++idx;
    for(const auto [id, p] : g[x])
    {
        if(p == f)
            continue;
        if(dfn[p])
        {
            low[x] = min(low[x], dfn[p]);
            continue;
        }
        tarjan(p, x);
        low[x] = min(low[p], low[x]);
        if(low[p] >= dfn[x])
            cnt++;
        if(low[p] > dfn[x])
            bridge.push_back(id);//判割边
    }
    if(cnt >= 2 || (cnt == 1 && f))
        cut.push_back(x);//判断的割点装进ans数组
}
void solve()
{
    ll n, m;
    cin >> n >> m;
    for(int i = 1; i <= m; ++i)
    {
        ll u, v;
        cin >> u >> v;
        g[u].push_back({i, v});
        g[v].push_back({i, u});
    }
    for(int i = 1; i <= n; ++i)
    {
        if(dfn[i])
            continue;
        tarjan(i, 0);
    }
    // cout << cut.size() << '\n';
    // sort(cut.begin(), cut.end());
    // for(const auto & p : cut)
    //     cout << p << ' ';
    // cout << '\n';
   // cout << cut.size() << " " << edg.size() << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
 //   cin >> _;
    while(_--)
        solve();
    return 0;
}