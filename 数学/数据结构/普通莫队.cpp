// https://www.luogu.com.cn/problem/P2709
// https://www.luogu.com.cn/problem/SP3267
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 1e6 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll a[N], has[N], ans[N];
ll cnt, len;
struct query
{
    ll l, r, id;
    bool operator < (const query & x)
    {
        if(x.l / len == l / len)
            return ((x.l / len) & 1) ? (r > x.r) : (r < x.r);
        return l / len < x.l / len;
    }
};

void add(int x)
{
    cnt -= has[a[x]] * has[a[x]];
    has[a[x]]++;
    cnt += has[a[x]] * has[a[x]];
}
void del(int x)
{
    cnt -= has[a[x]] * has[a[x]];
    has[a[x]]--;
    cnt += has[a[x]] * has[a[x]];
}
void solve()
{
    ll n, q, k;
    cin >> n >> q >> k;
    len = sqrt(n);
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    vector<query> qu;
    for(int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        qu.push_back({l, r, i});
    }
    sort(qu.begin(), qu.end());
    ll l = 1, r = 1;
    add(1);
    for(const auto & [u, v, id] : qu)
    {
        while(r < v)
            r++, add(r);
        while(r > v)
            del(r), r--;
        while(l < u)
            del(l), l++;
        while(l > u)
            l--, add(l);
        ans[id] = cnt;
    }
    for(int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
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