// https://acm.hdu.edu.cn/showproblem.php?pid=5833
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e5 + 10;
const ll MOD = 1e9 + 7;
const ll INF = 0x3f3f3f3f3f3f3f3f;

// n阶高斯消元法解异或方程组
// 输入增广矩阵，变为简化行阶梯型矩阵。返回 1 表示唯一解，0表示无解，-1表示无穷解
template<typename T = ll>
int Gauss(vector<vector<T>> & a, int _n = 0, int _m = 0)
{
    assert(a.size() > 1);
    int n = (_n > 0) ? _n : (a.size() - 1);
    int m = (_m > 0) ? _m : (a[1].size() - 1);
    int rank = 1;//维护当前行，其实就是矩阵的秩+1
    for(int i = 1; i <= m - 1; ++i)
    {
        if(rank >= n + 1)
            break;
        //寻找该列1元
        int mx = rank;
        for(int j = rank + 1; j <= n; ++j)
            if(a[j][i] > a[mx][i])
                mx = j;
        //判断是否为全0列
        if(a[mx][i] == 0)
            continue;
        //交换1元作为主元
        swap(a[rank], a[mx]);
        //消去同列所有元
        for(int j = 1; j <= n; ++j)
        {
            if(j == rank || a[j][i] == 0)
                continue;
            for(int k = i; k <= m; ++k)
                a[j][k] ^= a[rank][k];
        }
        rank++;
    }
    //判断解的情况
    for(int i = rank; i <= n; ++i)
        if(a[i][m] == 1)
            return 0;
    if(rank == m)
        return 1;
    return -1;
}


ll a[N];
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
ll fpow(ll a, ll b, ll mod)
{
    ll ret = 1;
    while(b)
    {
        if(b & 1)
            ret = ret * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ret;
}
void Init()
{
    EulerSieve(2000);
}
int op = 0;
void solve()
{
    op++;
    ll n;
    cin >> n;
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    vector<vector<ll>> b(n + 1, vector<ll>(pr.size() + 2));
    for(int i = 1; i <= n; ++i)
    {
        for(int j = 0; j < pr.size(); ++j)
        {
            ll t = a[i];
            while(t % pr[j] == 0)
                b[i][j + 1] ^= 1, t /= pr[j];
        }
    }
    int k = Gauss(b);
    cout << "Case #" << op << ":\n";
    if(k == 0)
    {
        cout << 0 << '\n';
        return;
    }
    ll cnt = 0;
    for(int i = 1; i <= n; ++i)
    {
        for(int j = 1; j <= pr.size(); ++j)
        {
            if(b[i][j] > 0)
            {
                cnt++;
                break;
            }
        }
    }
    cout << (fpow(2, n - cnt, MOD) - 1 + MOD) % MOD << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    Init();
    int _ = 1;
    cin >> _;
    while(_--)
        solve();
    return 0;
}