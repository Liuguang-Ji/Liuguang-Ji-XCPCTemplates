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

vector<pii> g[N];// {边编号, 终点}
int dfn[N], low[N];
stack<int> stk, estk;// 顶点栈、边栈
int idx, tot;
int bel[N];// bel[i]：第 i 条边所属的点双编号
vector<int> cut;
vector<int> VBCC[N];

void tarjan(ll x, ll fe)
{
    int cnt = 0;
    dfn[x] = low[x] = ++idx;
    stk.push(x);
    for(const auto [id, p] : g[x])
    {
        if(id == fe)
            continue;
        if(dfn[p])
        {
            low[x] = min(low[x], dfn[p]);
            if(dfn[p] < dfn[x])
                estk.push(id);// 只压入指向祖先的返祖边
            continue;
        }
        estk.push(id);// 树边入栈
        tarjan(p, id);
        low[x] = min(low[x], low[p]);
        if(low[p] >= dfn[x])
        {
            cnt++, ++tot;
            VBCC[tot].push_back(x);
            VBCC[tot].push_back(p);
            while(stk.top() != p)
            {
                VBCC[tot].push_back(stk.top());
                stk.pop();
            }
            stk.pop();
            while(1)
            {
                int k = estk.top();
                estk.pop();
                bel[k] = tot;
                if(k == id)
                    break;
            }
        }
    }
    if(cnt >= 2 || (cnt == 1 && fe))
        cut.push_back(x);
}