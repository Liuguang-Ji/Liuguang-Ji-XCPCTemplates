// https://www.luogu.com.cn/problem/P5782
// https://www.luogu.com.cn/problem/P5782
#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e6 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

vector<ll> g[N];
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
    ll n, m;
    cin >> n >> m;
    for(int i = 1; i <= m; ++i)
    {
        ll u, v, w1, w2;
        cin >> u >> w1 >> v >> w2;
        g[u + n * (1 - w1)].push_back(v + n * w2);
        g[v + n * (1 - w2)].push_back(u + n * w1);
    }
    for(int i = 1; i <= 2 * n; ++i)
    {
        if(dfn[i])
            continue;
        tarjan(i);
    }
    vector<ll> a(n + 1);
    for(int i = 1; i <= n; ++i)
    {
        if(col[i] == col[i + n])
        {
            cout << "IMPOSSIBLE\n";
            return;
        }
        if(col[i] > col[i + n])
            a[i] = 1;
    }
    cout << "POSSIBLE\n";
    for(int i = 1; i <= n; ++i)
        cout << a[i] << " ";
    cout << '\n';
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