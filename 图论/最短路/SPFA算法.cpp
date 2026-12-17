//模板https://www.starrycoding.com/problem/97
//时间复杂度 < O(nm)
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
ll dis[N];

void Init()
{

}
bool SPFA(int n, int st)//返回是否有负环
{
    memset(dis, 0x3f, sizeof(dis));
    dis[st] = 0;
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
            if(dis[x] + w < dis[y])
            {
                dis[y] = dis[x] + w;
                if(++cnt[y] >= n)
                    return 1;
                if(inq[y])
                    continue;
                q.push(y), inq[y] = 1;
            }
        }
    }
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
    if(SPFA(n, 1))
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
    Init();
    int _ = 1;
//    cin >> _;
    while(_--)
        solve();
    return 0;
}