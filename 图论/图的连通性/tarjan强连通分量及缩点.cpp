// 仅求强连通分量，输出各有不同请注意
// https://www.starrycoding.com/problem/93
// https://www.luogu.com.cn/problem/B3609
// https://www.luogu.com.cn/problem/U224391
// https://www.luogu.com.cn/problem/P1726
// 缩点 + Dag-DP 模板
// https://www.luogu.com.cn/problem/P3387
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

vector<int> g[N], ng[N];
int col[N], dfn[N], low[N];
bitset<N> ins;
stack<int> stk;
int idx, tot;

void tarjan(ll x)
{
    dfn[x] = low[x] = ++idx;
    stk.push(x);
    ins[x] = 1;
    for(const auto & p : g[x])
    {
        if(dfn[p])
        {
            if(ins[p])
                low[x] = min(low[x], dfn[p]);
            continue;
        }
        tarjan(p);
        low[x] = min(low[x], low[p]);
    }
    if(low[x] == dfn[x])
    {
        col[x] = ++tot;
        ins[x] = 0;
        while(stk.top() != x)
        {
            ll k = stk.top();
            stk.pop();
            ins[k] = 0;
            col[k] = tot;
        }
        stk.pop();
    }
}
void solve()
{
    idx = 0, tot = 0;
    int n, m;
    cin >> n >> m;
    for(int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    // 非连通图跑tarjan
    for(int i = 1; i <= n; ++i)
    {
        if(dfn[i])
            continue;
        tarjan(i);
    }
    // 缩点建立DAG新图
    for(int i = 1; i <= n; ++i)
        for(const auto & p : g[i])
            if(col[i] != col[p])
                ng[col[i]].push_back(col[p]);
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