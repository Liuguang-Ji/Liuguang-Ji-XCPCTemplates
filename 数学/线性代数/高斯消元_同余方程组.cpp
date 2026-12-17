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

ll inv[N];//预处理的逆元数组，大质数也可以用在线逆元

// n阶高斯消元法解方程组
// 输入增广矩阵，变为简化行阶梯型矩阵。返回 1 表示唯一解，0表示无解，-1表示无穷解
template <typename T = ll>
int Gauss(vector<vector<T>> &a, T p, int _n = 0, int _m = 0)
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
            if (a[j][i] > a[mx][i])
                mx = j;
        // 判断是否为全0列
        if (a[mx][i] == 0)
            continue;
        // 交换最大元作为主元
        swap(a[rank], a[mx]);
        // 归一化
        for (int j = i + 1; j <= m; ++j)
            a[rank][j] = a[rank][j] * inv[a[rank][i]] % p;
        a[rank][i] = 1;
        // 消去同列所有元
        for (int j = 1; j <= n; ++j)
        {
            if (j == rank)
                continue;
            T t = a[j][i];
            for (int k = i; k <= m; ++k)
                a[j][k] = (a[j][k] - t * a[rank][k] % p + p) % p;
        }
        rank++;
    }
    // 判断解的情况
    for (int i = rank; i <= n; ++i)
        if (a[i][m] > 0)
            return 0;
    if (rank == m)
        return 1;
    return -1;
}