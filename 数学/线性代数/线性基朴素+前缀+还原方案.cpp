// 求第 k 小：https://loj.ac/p/114
// 求最大异或：https://www.luogu.com.cn/problem/P3812
// 区间最大异或：https://codeforces.com/problemset/problem/1100/F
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

struct LinearBasis
{
    int sum = 0;
    vector<ll> a;

    LinearBasis operator + (const LinearBasis & x) const
    {
        LinearBasis ret;
        ret.a = a;
        for(const auto & p : x.a)
            ret.insert(p);
        return ret;
    }

    void insert(ll x)
    {
        sum++;
        for(auto & p : a)
            x = min(x, x ^ p);
        for(auto & p : a)
            p = min(p, x ^ p);
        if(x)
            a.push_back(x);
    }
    bool is_in(ll x)
    {
        if(x == 0)
            return sum > a.size() ? 1 : 0;
        for(auto & p : a)
            x = min(x, x ^ p);
        return x == 0;
    }
    ll getmax(ll x = 0)
    {
        ll ret = x;
        for(const auto & p : a)
            ret = max(ret, ret ^ p);
        return ret;
    }
    ll getmin(ll x = 0) const
    {
        ll ret = x;
        bool flag = 1;
        while(flag)
        {
            flag = 0;
            for(const auto & p : a)
                if((ret ^ p) < ret)
                    ret ^= p, flag = 1;
        }
        return ret;
    }
    ll getkth(ll k)
    {
        sort(a.begin(), a.end());
        if(sum > a.size())
            --k;
        ll ret = 0;
        for(const auto & p : a)
        {
            if(k & 1)
                ret ^= p;
            k >>= 1;
        }
        if(k)
            return -1;
        else
            return ret;
    }
};

struct PrefixLinearBasis
{
    int n = 0, sum = 0;
    vector<ll> a;
    vector<int> t;

    PrefixLinearBasis operator + (const PrefixLinearBasis & lb) const
    {
        PrefixLinearBasis ret = lb;
        ret.n = max(n, lb.n);
        for(int i = 0; i <= n; ++i)
            if(t[i] >= 0)
                ret.insert(a[i], t[i]);
        return ret;
    }

    PrefixLinearBasis(int _n) : n(_n)
    {
        a.assign(n + 1, 0);
        t.assign(n + 1, -1);
    }
    void insert(ll x, int y = 1e9)
    {
        ++sum;
        for(int i = n; i >= 0; --i)
        {
            if(x >> i & 1)
            {
                if(y > t[i])
                    swap(a[i], x), swap(t[i], y);
                x ^= a[i];
            }
        }
    }
    bool is_in(ll x, int y = 0)
    {
        //这里的0指能否在使用向量的情况下构造出0，注意到0总是在线性空间中
        if(x == 0)
        {
            ll cnt = 0;
            for(int i = n; i >= 0; --i)
                if(t[i] >= y && a[i] > 0)
                    cnt++;
            return sum - y + 1 > cnt ? 1 : 0;//注意特判0的方法并不确定
        }
        for(int i = n; i >= 0; --i)
            if((x >> i & 1) && t[i] >= y)
                x ^= a[i];
        return x == 0;
    }
    ll getmax(ll x = 0, int y = 0)
    {
        ll ret = x;
        for(int i = n; i >= 0; --i)
            if(t[i] >= y)
                ret = max(ret, ret ^ a[i]);
        return ret;
    }
    ll getkth(ll k, int y = 0)
    {
        LinearBasis lb;
        for(int i = 0; i <= n; ++i)
            if(t[i] >= y)
                lb.insert(a[i]);
        return lb.getkth(k);
    }
};

struct RecoverLinearBasis
{
    int n = 0, cnt = 0;
    vector<ll> a;
	vector<ull> mask;
	vector<int> idd;

    RecoverLinearBasis(int _n) : n(_n)
    {
        a.assign(n + 1, 0);
        mask.assign(n + 1, 0);
	}
    void insert(ll x, int idx)
    {
		ull cur_mask = 1ull << cnt;
        for(int i = n; i >= 0; --i)
        {
            if(((x >> i) & 1) == 0)
                continue;
            if(a[i] == 0)
            {
                a[i] = x;
                mask[i] = cur_mask;
				idd.push_back(idx);
				cnt++;
				return;
            }
            x ^= a[i];
			cur_mask ^= mask[i];
        }
    }
	vector<int> recover(ll x)
    {
		ull pick = 0;
		for(int i = n; i >= 0; --i)
        {
			if(((x >> i) & 1) == 0)
                continue;
			if(a[i] == 0)
                return {};
			x ^= a[i];
			pick ^= mask[i];
		}
		vector<int> ret;
		for(int i = 0; i <= cnt - 1; ++i)
			if(pick & (1ull << i))
                ret.push_back(idd[i]);
		return ret;
	}
};

void solve()
{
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