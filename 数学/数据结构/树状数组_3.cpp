/*
第三类树状数组：区间修改区间求和
https://www.starrycoding.com/problem/41
*/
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

ll a[N];
int n, q;

struct BIT
{
	ll trd[N], trid[N];
	ll lowbit(ll x)
	{
		return x & (-x);
	}
	void updata(int k, ll x)
	{
		for (int i = k; i <= n; i += lowbit(i))
		{
			trd[i] += x;
			trid[i] += k * x;
		}
	}
	ll getsum(int k)
	{
		ll ret = 0;
		for (int i = k; i > 0; i -= lowbit(i))
			ret += (k + 1) * trd[i] - trid[i];
		return ret;
	}
	ll getsum(int l, int r)
	{
		return getsum(r) - getsum(l - 1);
	}
}bit;

void solve()
{
	cin >> n >> q;
	for (int i = 1; i <= n; ++i)
		cin >> a[i];
	for (int i = 1; i <= n; ++i)
	{
		bit.updata(i, a[i]);
		bit.updata(i + 1, -a[i]);
	}
	for (int i = 1; i <= q; ++i)
	{
		int tag = 0;
		cin >> tag;
		if (tag == 1)
		{
			ll l, r, v;
			cin >> l >> r >> v;
			bit.updata(l, v);
			bit.updata(r + 1, -v);
		}
		else
		{
			ll l, r;
			cin >> l >> r;
			cout << bit.getsum(l, r) << "\n";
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
