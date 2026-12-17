// https://www.luogu.com.cn/problem/P1903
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

int a[N], has[N], ans[N];
int cnt, len;
struct query
{
    int l, r, t, id;
    bool operator < (const query & x)
    {
        if(x.l / len == l / len)
        {
            if(x.r / len == r / len)
                return t < x.t;
            return r / len < x.r / len;
        }
        return l / len < x.l / len;
    }
};
struct modify
{
    int p, w;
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
void updata(modify & x, int l, int r)
{
    auto & [p, w] = x;
    if(p >= l && p <= r)
        del(p);
    swap(a[p], w);
    if(p >= l && p <= r)
        add(p);
}
void solve()
{
    int n, q;
    cin >> n >> q;
    len = pow(n, 0.67l);
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    vector<modify> mdf;
    vector<query> qu;
    for(int i = 1; i <= q; ++i)
    {
        char ch;
        cin >> ch;
        if(ch == 'Q')
        {
            int l, r;
            cin >> l >> r;
            qu.push_back({l, r, (int)mdf.size(), (int)qu.size() + 1});
        }
        else
        {
            int p, w;
            cin >> p >> w;
            mdf.push_back({p, w});
        }
    }
    sort(qu.begin(), qu.end());
    int l = 1, r = 1, now = 0;
    add(1);
    for(const auto & [u, v, t, id] : qu)
    {
        while(now < t)
            updata(mdf[now], l, r), now++;
        while(now > t)
            now--, updata(mdf[now], l, r);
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
    for(int i = 1; i <= qu.size(); ++i)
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