#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

struct DSU//启发式合并 + 可撤销
{
    int n;
    vector<int> fa, sz;
    struct Info
    {
        ll x, y;// x -> y
    };
    stack<Info> stk;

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
        return find(fa[x]);
    }
    void merge(int x, int y)
    {
        int dx = find(x);
        int dy = find(y);
        if(dx != dy)
        {
            if(sz[dx] > sz[dy])
                swap(dx, dy);
            stk.push({dx, dy});
            sz[dy] += sz[dx];
            fa[dx] = dy;
        }
    }
    bool judge(int x, int y)
    {
        return find(x) == find(y);
    }
    void rollback()
    {
        assert(stk.size());
        auto [x, y] = stk.top();
        stk.pop();
        sz[y] -= sz[x];
        fa[x] = x;
    }
};

void solve()
{
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    int _ = 1;
 //   cin >> _;
    while(_--)
        solve();
    return 0;
}