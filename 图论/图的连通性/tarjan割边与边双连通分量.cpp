// 割边 https://www.luogu.com.cn/problem/U582665
// 边双连通分量 https://www.luogu.com.cn/problem/P8436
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

vector<pii> g[N], ng[N];
int col[N], dfn[N], low[N];
stack<int> stk;
int idx, tot;
vector<int> bridge;//存储割边

void tarjan(int x, int fe)
{
    dfn[x] = low[x] = ++idx;
    stk.push(x);
    for(const auto & [id, p] : g[x])
    {
        if(id == fe)
            continue;
        if(dfn[p])
        {
            low[x] = min(low[x], dfn[p]);
            continue;
        }
        tarjan(p, id);
        low[x] = min(low[x], low[p]);
        if(dfn[x] < low[p])
            bridge.push_back(id);//存割边
    }
    if(low[x] == dfn[x])
    {
        col[x] = ++tot;
        while(stk.top() != x)
        {
            ll k = stk.top();
            stk.pop();
            col[k] = tot;
        }
        stk.pop();
    }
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
    vector<vector<ll>> EBCC(tot + 1);
    for(int i = 1; i <= n; ++i)
        EBCC[col[i]].push_back(i);
    cout << tot << '\n';
    for(int i = 1; i <= tot; ++i)
    {
        cout << EBCC[i].size() << " ";
        for(const auto & p : EBCC[i])
            cout << p << " ";
        cout << '\n';
    }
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