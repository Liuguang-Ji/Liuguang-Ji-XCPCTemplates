//最大异或对https://www.starrycoding.com/problem/89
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

struct Trie
{
    struct Info
    {
        ll val = 0;
        int son[2] = {0, 0};
    };
    vector<Info> tr;
    ll idx = 0, base = 31;

    Trie(ll _base = 31) : base(_base), idx(0) { tr.emplace_back(); }
    void insert(ll x)
    {
        int o = 0;
        tr[o].val++;
        for(int i = base; i >= 0; --i)
        {
            int w = (x >> i) & 1;
            if(tr[o].son[w])
                o = tr[o].son[w];
            else
            {
                tr[o].son[w] = ++idx;
                tr.emplace_back();
                o = tr[o].son[w];
            }
            tr[o].val++;
        }
    }
    ll getmin(ll x)
    {
        ll ret = 0;
        int o = 0;
        for(int i = base; i >= 0; --i)
        {
            ll w = (x >> i) & 1;
            if(tr[o].son[w])
                o = tr[o].son[w];
            else
            {
                ret |= (1ll << i);
                o = tr[o].son[w ^ 1];
            }
        }
        return ret;
    }
    ll getmax(ll x)
    {
        ll ret = 0, o = 0;
        for(int i = base; i >= 0; --i)
        {
            ll w = (x >> i) & 1;
            if(tr[o].son[w ^ 1])
            {
                ret |= (1ll << i);
                o = tr[o].son[w ^ 1];
            }
            else
                o = tr[o].son[w];
        }
        return ret;
    }
    ll getkth(ll x, int k)//返回第 k 小的数
    {
        int o = 0, cur = 0;
        ll ret = 0;
        for(int i = base; i >= 0; --i)
        {
            ll w = (x >> i) & 1;
            int u = tr[o].son[w], v = tr[o].son[w ^ 1];
            if(u == 0 || cur + tr[u].val < k)
            {
                if(u)
                    cur += tr[u].val;
                o = v;
                ret |= (1ll << i);
            }
            else
                o = u;
        }
        return ret;
    }
};
ll a[N];

void solve()
{
    ll n;
    cin >> n;
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    ll ans = 0;
    Trie T;
    T.insert(a[1]);
    for(int i = 2; i <= n; ++i)
    {
        ans = max(ans, T.getmax(a[i]));
        T.insert(a[i]);
    }
    cout << ans << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
//    cin >> _;
    while(_--)
        solve();
    return 0;
}