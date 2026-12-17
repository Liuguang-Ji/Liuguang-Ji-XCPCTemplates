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

template<class T = ll>
struct Matrix : vector<vector<T>>
{
    ll n, m;

    Matrix() : n(0), m(0) {}
    Matrix(int _n) : n(_n), m(_n) { (*this).assign(n + 1, vector<T>(m + 1)); }
    Matrix(int _n, int _m) : n(_n), m(_m) { (*this).assign(n + 1, vector<T>(m + 1)); }
    Matrix(const vector<vector<T>> & a) : vector<vector<T>>(a)
    {
        assert(!a.empty() && !a[0].empty());  // 防止空矩阵
        n = a.size() - 1, m = a[0].size() - 1;
    }
    friend Matrix operator + (const Matrix & A, const Matrix & B)
    {
        assert(A.m == B.m && A.n == B.n);
        Matrix ret(A.n, B.m);
        for(int i = 1; i <= A.n; ++i)
            for(int j = 1; j <= B.m; ++j)
                ret[i][j] = A[i][j] + B[i][j];
        return ret;
    }
    friend Matrix operator - (const Matrix & A, const Matrix & B)
    {
        assert(A.m == B.m && A.n == B.n);
        Matrix ret(A.n, B.m);
        for(int i = 1; i <= A.n; ++i)
            for(int j = 1; j <= B.m; ++j)
                ret[i][j] = A[i][j] - B[i][j];
        return ret;
    }
    friend Matrix operator * (const Matrix & A, const Matrix & B)
    {
        assert(A.m == B.n);
        Matrix ret(A.n, B.m);
        for(int i = 1; i <= A.n; ++i)
            for(int j = 1; j <= B.m; ++j)
                for(int k = 1; k <= A.m; ++k)
                    ret[i][j] += A[i][k] * B[k][j];
        return ret;
    }
    friend Matrix operator * (const Matrix & A, T k)
    {
        Matrix ret(A.n, A.m);
        for(int i = 1; i <= A.n; ++i)
            for(int j = 1; j <= A.m; ++j)
                ret[i][j] = A[i][j] * k;
        return ret;
    }
    friend Matrix operator * (T k, const Matrix & A) { return A * k; }
    Matrix& operator += (const Matrix & B) { return (*this) = (*this) + B; }
    Matrix& operator -= (const Matrix & B) { return (*this) = (*this) - B; }
    Matrix& operator *= (const Matrix & B) { return (*this) = (*this) * B; }
    Matrix& operator *= (ll k) { return (*this) = (*this) * k; }

    Matrix fpow(ll b)
    {
        assert(n == m);
        Matrix ret(n), a = (*this);
        for(int i = 1; i <= n; ++i)
            ret[i][i] = 1;
        while(b)
        {
            if(b & 1)
                ret = ret * a;
            a = a * a;
            b >>= 1;
        }
        return ret;
    }
    T det(ll mod = MOD)//运用辗转相除避免除法/逆元 故只适用于整数矩阵
    {
        assert(n == m);
        Matrix a = (*this);
        int flag = 1;
        for(int i = 1; i <= n; ++i)
        {
            for(int j = i + 1; j <= n; ++j)
            {
                while(a[i][i])
                {
                    T t = a[j][i] / a[i][i];
                    for(int k = i; k <= n; ++k)
                        a[j][k] = (a[j][k] - t * a[i][k] % mod + mod) % mod;
                    swap(a[i], a[j]), flag = -flag;
                }
                swap(a[i], a[j]), flag = -flag;
            }
        }
        T ret = 1;
        for(int i = 1; i <= n; ++i)
            ret = ret * a[i][i] % mod;
        return (flag * ret + mod) % mod;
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