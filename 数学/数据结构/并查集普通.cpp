//https://www.luogu.com.cn/problem/P3367
//https://www.starrycoding.com/problem/68
// 注意SC的题面不同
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

struct DSU//启发式合并 + 路径压缩
{
    int n;
    vector<int> fa, sz;
    explicit DSU(int n) : n(n)
    {
        fa.assign(n + 1, 0);
        sz.assign(n + 1, 1);
        for (int i = 1; i <= n; i++)
            fa[i] = i;
    }
    int find(int x)
    {
        if(fa[x] == x)
            return x;
        return fa[x] = find(fa[x]);
    }
    void merge(int x, int y)
    {
        int dx = find(x);
        int dy = find(y);
        if(dx != dy)
        {
            if(sz[dx] > sz[dy])
                swap(dx, dy);
            sz[dy] += sz[dx];
            fa[dx] = dy;
        }
    }
    bool judge(int x, int y)
    {
        return find(x) == find(y);
    }
};
void solve()
{
    int n, m;
    cin >> n >> m;
    DSU dsu(n);
    while(m--)
    {
        int op;
        cin >> op;
        if(op == 1)
        {
            int x, y;
            cin >> x >> y;
            dsu.merge(x, y);
        }
        else
        {
            int x, y;
            cin >> x >> y;
            if(dsu.judge(x, y))
                cout << "Y\n";
            else
                cout << "N\n";
        }
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    //cin >> _;
    while(_--)
        solve();
    return 0;
}