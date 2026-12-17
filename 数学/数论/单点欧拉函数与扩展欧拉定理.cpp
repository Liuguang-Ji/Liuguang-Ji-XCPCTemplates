/*
扩展欧拉定理 欧拉降幂
https://www.luogu.com.cn/problem/P5091
https://www.starrycoding.com/problem/128
注意输入顺序不同
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
const int N = 2e6 + 10;
const int MOD = 1e9 + 7;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll fpow(ll a, ll b, ll mod)
{
	ll ret = 1;
	while (b)
	{
		if (b & 1)
			ret = ret * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return ret % mod;
}
ll phi(ll n)
{
	ll ret = n;
	for (ll i = 2; i * i <= n; ++i)
	{
		if (n % i)
			continue;
		ret = ret / i * (i - 1);
		while (n % i == 0)
			n /= i;
	}
	if (n > 1)
		ret = ret / n * (n - 1);
	return ret;
}
void solve()
{
	ll a, n;
	string s;
	cin >> a >> n >> s;
	ll ph = phi(n);

	bool flag = 0;
	//秦九韶算法 -> 大数对小数取模可以不用高精度
	ll b = 0;
	for (int i = 0; i < s.size(); ++i)
	{
		if(b * 10 + s[i] - '0' >= ph)
			flag = 1;
		b = (b * 10 + s[i] - '0') % ph;
	}
	if(flag)
		b += ph;
	cout << fpow(a, b, n) << '\n';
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