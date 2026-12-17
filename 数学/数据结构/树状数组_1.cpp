/*
第一类树状数组：单点修改区间求和
https://www.luogu.com.cn/problem/P3374
https://www.starrycoding.com/problem/40
*/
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

ll a[N];

template<class T = ll>
struct BIT
{
	int n;
	vector<T> tr;

	BIT(int _n = 0) : n(_n) { tr.assign(n + 1, T{}); }

    ll lowbit(ll x) { return x & (-x); }

    void modify(int k, T x)
    {
        for(int i = k; i <= n; i += lowbit(i))
            tr[i] += x;
    }
    T query(int k)
    {
        T ret = 0;
        for(int i = k; i > 0; i -= lowbit(i))
            ret += tr[i];
        return ret;
    }
	T query(int l, int r) { return query(r) - query(l - 1); }
};

void solve()
{
	ll n, q;
    cin >> n >> q;
	for(int i = 1; i <= n; ++i)
		cin >> a[i];
	BIT<ll> bit(n);
	for(int i = 1; i <= n; ++i)
		bit.modify(i, a[i]);
	for(int i = 1; i <= q; ++i)
	{
		int op;
		cin >> op;
		if (op == 1)
		{
			ll k, v;
			cin >> k >> v;
			bit.modify(k, v);
		}
		else
		{
			ll l, r;
			cin >> l >> r;
			cout << bit.query(l, r) << '\n';
		}
	}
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
