// 割点 https://www.luogu.com.cn/problem/P3388
// 点双连通分量1 https://www.luogu.com.cn/problem/P8435
// 点双连通分量2 https://www.luogu.com.cn/problem/B3610
// 注意两个题对孤立点的定义不同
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

vector<int> g[N], ng[2 * N];
int dfn[N], low[N];
stack<int> stk;
int idx, tot;
vector<int> cut;// 存储割边
vector<int> VBCC[N], col[N];// col 可选，记录每条边属于的方点

void tarjan(ll x, ll f)
{
    int cnt = 0;
    dfn[x] = low[x] = ++idx;
    stk.push(x);
    for(const auto p : g[x])
    {
        if(dfn[p])
        {
            low[x] = min(low[x], dfn[p]);
            continue;
        }
        tarjan(p, x);
        low[x] = min(low[p], low[x]);
        if(low[p] >= dfn[x])
        {
            cnt++;
            VBCC[++tot].push_back(x);
            VBCC[tot].push_back(p);
            while(stk.top() != p)
            {
                int k = stk.top();
                stk.pop();
                VBCC[tot].push_back(k);
            }
            stk.pop();
        }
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
        if(u != v)
        {
            g[u].push_back(v);
            g[v].push_back(u);
        }
    }
    for(int i = 1; i <= n; ++i)
    {
        if(dfn[i])
            continue;
        if(g[i].size() == 0)
            VBCC[++tot].push_back(i);
        else
            tarjan(i, 0);
    }
    
    // 记录每个点在dfn树向上属于哪个方点
    vector<ll> bel(n + 1);
    for(int i = 1; i <= tot; ++i)
        for(int j = 1; j < VBCC[i].size(); ++j)
            bel[VBCC[i][j]] = n + i;
    // 维护每条边属于那个方点，使用 g 的相同映射
    for(int i = 1; i <= n; ++i)
    {
        for(const auto & v : g[i])
        {
            ll u = i;
            ll w = (dfn[u] > dfn[v] ? u : v);
            col[i].push_back(bel[w]);
        }
    }

    // 建圆方树
    for(int i = 1; i <= tot; ++i)
    {
        for(const auto & p : VBCC[i])
        {
            ng[i + n].push_back(p);
            ng[p].push_back(i + n);
        }
    }

    cout << tot << "\n";
    for(int i = 1; i <= tot; ++i)
    {
        cout << VBCC[i].size() << " ";
        for(const auto & p : VBCC[i])
            cout << p << " ";
        cout << '\n';
    }
    cout << '\n';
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