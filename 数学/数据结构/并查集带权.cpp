//https://www.luogu.com.cn/problem/P8779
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

struct DSU//带权 + 启发式合并 + 路径压缩
{
    int n;
    vector<int> fa, sz;
    vector<ll> dis;
    explicit DSU(int n) : n(n)
    {
        fa.assign(n + 1, 0);
        sz.assign(n + 1, 1);
        dis.assign(n + 1, 0);
        for(int i = 1; i <= n; i++)
            fa[i] = i;
    }
    int find(int x)
    {
        if(fa[x] == x)
            return x;
        int root = find(fa[x]);
        dis[x] += dis[fa[x]];
        fa[x] = root;
        return fa[x];
    }
    void merge(int x, int y, ll w = 0)
    {
        int dx = find(x);
        int dy = find(y);
        w = dis[y] - dis[x] + w;
        if(dx != dy)
        {
            if(sz[dx] > sz[dy])
                swap(dx, dy), w = -w;
            sz[dy] += sz[dx];
            fa[dx] = dy;
            dis[dx] = w;
        }
    }
    bool judge(int x, int y)
    {
        return find(x) == find(y);
    }
    ll query(int x, int y)
    {
        if(judge(x, y))
            return dis[x] - dis[y];
        return INF;
    }
};
void Init()
{

}
void solve()
{
    ll n, m, q;
    cin >> n >> m >> q;
    DSU dsu(n);
    for(int i = 1; i <= m; ++i)
    {
        ll l, r, w;
        cin >> l >> r >> w;
        dsu.merge(r, l - 1, w);
    }
    for(int i = 1; i <= q; ++i)
    {
        ll l, r;
        cin >> l >> r;
        if(dsu.judge(l - 1, r))
            cout << dsu.query(r, l - 1) << '\n';
        else
            cout << "UNKNOWN\n";
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    Init();
    int _ = 1;
    //cin >> _;
    while(_--)
        solve();
    return 0;
}