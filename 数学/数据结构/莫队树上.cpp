// https://www.luogu.com.cn/problem/SP10707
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

ll a[N], L[N], R[N], vis[N];
ll seq[2 * N];

const int M = 21, lg = 20;
vector<int> g[N];
ll idx = 0;
int dep[N], st[N][M], fa[N];

ll has[N], ans[N];
ll cnt, len;

struct query
{
    ll l, r, id, lc;
    bool operator < (const query & x)
    {
        if(x.l / len == l / len)
            return ((x.l / len) & 1) ? (r > x.r) : (r < x.r);
        return l / len < x.l / len;
    }
};

void add(int x)
{
    has[a[x]]++;
    if(has[a[x]] == 1)
        cnt++;
}
void del(int x)
{
    has[a[x]]--;
    if(has[a[x]] == 0)
        cnt--;
}
void modify(ll x)
{
  //  cout << x << " ";
  // cout << '\n';
    if(vis[x])
        del(x);
    else
        add(x);
    vis[x] ^= 1;
}
void dfs(int x, int f)
{
    fa[x] = f;
    dep[x] = dep[f] + 1;
    L[x] = ++idx;
    seq[idx] = x;
    for(const auto & p : g[x])
    {
        if(p == f)
            continue;
        dfs(p, x);
    }
    R[x] = ++idx;
    seq[idx] = x;
}
int lca(int x, int y)//返回 x 和 y 最近公共祖先的函数
{
	if(dep[x] < dep[y])
 		swap(x, y);
	for(int i = lg; i >= 0; --i)
		if (dep[st[x][i]] >= dep[y])
			x = st[x][i];
	if(x == y)
		return x;
	for(int i = lg; i >= 0; --i)
		if(st[x][i] != st[y][i])
			x = st[x][i], y = st[y][i];
	return st[x][0];
}

void Init()
{
    
}
void solve()
{
    ll n, q;
    cin >> n >> q;
    len = sqrt(2 * n);
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    vector<ll> X;
    for(int i = 1; i <= n; ++i)
        X.push_back(a[i]);
    sort(X.begin(), X.end());
    X.erase(unique(X.begin(), X.end()), X.end());
    for(int i = 1; i <= n; ++i)
        a[i] = lower_bound(X.begin(), X.end(), a[i]) - X.begin() + 1;
    for(int i = 1; i < n; ++i)
    {
        ll u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    for(int i = 1; i <= n; ++i)
        st[i][0] = fa[i];
    for(int i = 1; i <= lg; ++i)
        for(int j = 1; j <= n; ++j)
            st[j][i] = st[st[j][i - 1]][i - 1];
    vector<query> qu;
    for(int i = 1; i <= q; ++i)
    {
        ll l, r;
        cin >> l >> r;
        if(L[l] > L[r])
            swap(l, r);
        ll lc = lca(l, r);
        if(lc == l)
            qu.push_back({L[l], L[r], i, 0});
        else
            qu.push_back({R[l], L[r], i, lc});
    }
    sort(qu.begin(), qu.end());
    ll l = 1, r = 1;
    modify(seq[1]);
    for(const auto & [u, v, id, lc] : qu)
    {
        while(r < v)
            r++, modify(seq[r]);
        while(r > v)
            modify(seq[r]), r--;
        while(l < u)
            modify(seq[l]), l++;
        while(l > u)
            l--, modify(seq[l]);
        if(lc)
            modify(lc);
        ans[id] = cnt;
        if(lc)
            modify(lc);
    }
    for(int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    Init();
    int _ = 1;
 //   cin >> _;
    while(_--)
        solve();
    return 0;
}