//模板https://www.starrycoding.com/problem/43
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
const int N = 2e6 + 10;
const int MOD = 1e9 + 7;
const ll INF = 0x3f3f3f3f3f3f3f3f;

bitset<N> vis;
vector<int> pr;

void EulerSieve(ll n)//欧拉筛
{
	pr.clear();
	vis.reset();
	vis[0] = vis[1] = 1;
	for (ll i = 2; i <= n; ++i)
	{
		if (!vis[i])
			pr.push_back(i);
		for (ll j = 0; j < pr.size() && i * pr[j] <= n; ++j)
		{
			vis[i * pr[j]] = 1;
			if (i % pr[j] == 0)
				break;
		}
	}
}
int main()
{
	int n;
	cin >> n;
	EulerSieve(n);
	for (int i = 0; i < pr.size(); ++i)//主函数打印 1 - n 的质数
		cout << pr[i] << ' ';
	return 0;
}