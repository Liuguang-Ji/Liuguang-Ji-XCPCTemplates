//https://www.luogu.com.cn/problem/P2455
//https://www.luogu.com.cn/problem/P3389
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 1000 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

double eps = 1e-8;

// n阶高斯消元法解方程组
// 输入增广矩阵，变为简化行阶梯型矩阵。返回 1 表示唯一解，0表示无解，-1表示无穷解
template <typename T = double>
int Gauss(vector<vector<T>> &a, int _n = 0, int _m = 0)
{
    assert(a.size() > 1);
    int n = (_n > 0) ? _n : (a.size() - 1);
    int m = (_m > 0) ? _m : (a[1].size() - 1);
    int rank = 1; // 维护当前行，其实就是矩阵的秩+1
    for (int i = 1; i <= m - 1; ++i)
    {
        if (rank >= n + 1)
            break;
        // 寻找该列最大元
        int mx = rank;
        for (int j = rank + 1; j <= n; ++j)
            if (abs(a[j][i]) > abs(a[mx][i]))
                mx = j;
        // 判断是否为全0列
        if (abs(a[mx][i]) <= eps)
            continue;
        // 交换最大元作为主元
        swap(a[rank], a[mx]);
        // 归一化
        for (int j = i + 1; j <= m; ++j)
            a[rank][j] /= a[rank][i];
        a[rank][i] = 1;
        // 消去同列所有元
        for (int j = 1; j <= n; ++j)
        {
            if (j == rank)
                continue;
            T t = a[j][i];
            for (int k = i; k <= m; ++k)
                a[j][k] -= t * a[rank][k];
        }
        rank++;
    }
    // 判断解的情况
    for (int i = rank; i <= n; ++i)
        if (abs(a[i][m]) > eps)
            return 0;
    if (rank == m)
        return 1;
    return -1;
}
void solve()
{
    ll n;
    cin >> n;
    vector<vector<double>> a(n + 1, vector<double>(n + 2));
    for(int i = 1; i <= n; ++i)
        for(int j = 1; j <= n + 1; ++j)
            cin >> a[i][j];
    int k = Gauss(a);
    if(k == -1)
        cout << 0 << '\n';
    else if(k == 0)
        cout << -1 << '\n';
    else
    {
        for(int i = 1; i <= n; ++i)
            cout << "x" << i << "=" << a[i][n + 1] << '\n';
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(2);
    int _ = 1;
   // cin >> _;
    while(_--)
        solve();
    return 0;
}