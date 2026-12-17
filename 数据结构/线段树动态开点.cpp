//https://www.luogu.com.cn/problem/P13825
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

struct SegmentTree
{
	struct LazyTag
	{
		ll w = 0;
		friend LazyTag operator + (const LazyTag & x, const LazyTag & y)
		{
			return {x.w + y.w};
		}
		void init() { w = 0; }
	};
	struct Info
	{
		ll sum = 0;
		friend Info operator + (const Info & x, const Info & y)
		{
			return {x.sum + y.sum};
		}
	};
	struct Node
	{
		Info info;
		LazyTag lz;
		int ls = 0, rs = 0;
	};

	ll L, R;
	vector<Node> tr;
	SegmentTree(ll l, ll r) : L(l), R(r), tr(2) {}
	SegmentTree() : L(0), R(1e18), tr(2) {}

	void updata(int o, ll s, ll e, LazyTag x)
	{
		tr[o].info.sum += x.w * (e - s + 1);
		tr[o].lz = tr[o].lz + x;
	}
	void pushup(int o)
	{
		tr[o].info = tr[tr[o].ls].info + tr[tr[o].rs].info;
	}
    void pushdown(int o, ll s, ll e)
    {
        ll mid = s + (e - s) / 2;
        if(tr[o].ls == 0)
        {
            tr[o].ls = tr.size();
			tr.emplace_back();
        }
        updata(tr[o].ls, s, mid, tr[o].lz);
        if(tr[o].rs == 0)
        {
            tr[o].rs = tr.size();
			tr.emplace_back();
        }
        updata(tr[o].rs, mid + 1, e, tr[o].lz);
        tr[o].lz.init();
    }
	void modify(ll l, ll r, LazyTag x, int o, ll s, ll e)
	{
		if(s >= l && e <= r)
		{
			updata(o, s, e, x);
			return;
		}
        pushdown(o, s, e);
		ll mid = s + (e - s) / 2;
		if(mid >= l)
			modify(l, r, x, tr[o].ls, s, mid);
		if(mid + 1 <= r)
			modify(l, r, x, tr[o].rs, mid + 1, e);
		pushup(o);
	}
	Info query(const ll & l, const ll & r, int o, ll s, ll e)
	{
		if(s >= l && e <= r)
			return tr[o].info;
        pushdown(o, s, e);
		ll mid = s + (e - s) / 2;
		if(r <= mid)
			return query(l, r, tr[o].ls, s, mid);
		if(l > mid)
			return query(l, r, tr[o].rs, mid + 1, e);
		return query(l, r, tr[o].ls, s, mid) + query(l, r, tr[o].rs, mid + 1, e);
	}
	void modify(ll l, ll r, LazyTag x) { modify(l, r, x, 1, L, R); }
	Info query(ll l, ll r) { return query(l, r, 1, L, R); }
};

void solve()
{
    ll n, q;
    cin >> n >> q;
    SegmentTree seg(1, n + 1);
    while(q--)
    {   
        int op;
        cin >> op;
        if(op == 1)
        {
            ll l, r, x;
            cin >> l >> r >> x;
            seg.modify(l, r, {x});
        }
        else
        {
            ll l, r;
            cin >> l >> r;
            cout << (ull)(seg.query(l, r).sum + (lll)(r - l + 1) * (r + l) / 2) << '\n';
        }
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    int _ = 1;
   // cin >> _;
    while(_--)
        solve();
    return 0;
}