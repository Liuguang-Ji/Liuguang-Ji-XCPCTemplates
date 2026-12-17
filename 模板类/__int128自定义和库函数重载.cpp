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

ostream &operator<<(ostream &os, lll n)
{
    string s;
    if(n == 0)
        return os << "0";
    bool flag = (n < 0);
    if(n < 0)
        n = -n;
    while(n)
    {
        s += '0' + n % 10;
        n /= 10;
    }
    if(flag)
        s += '-';
    reverse(s.begin(), s.end());
    return os << s;
}
istream &operator>>(istream &in, lll &n)
{
    string s;
    in >> s;
    int i = 0;
    bool neg = (s[0] == '-');
    if (neg || s[0] == '+')
        ++i;
    n = 0;
    for (; i < s.size(); i++)
        n = n * 10 + (s[i] - '0');
    if (neg)
        n = -n;
    return in;
}

ll Sqrt(ll n)
{
    ll x, lst = n;
    while (1)
    {
        x = (lst + (n / lst)) / 2;
        if (x >= lst)
        {
            if (lst * lst == n)
                return lst;
            return -1;
        }
        lst = x;
    }
}

double dpow(double a, ll b)
{
    double z = 1;
    while(b)
    {
        if(b & 1)
            z = z * a;
        a = a * a;
        b >>= 1;
    }
    return z;
}
double GetRoot(ll n, ll m)
{
    double x, lst = n;
    while(1)
    {
        x = lst - ((dpow(lst, m) - n) / (m * dpow(lst, m - 1)));
        if (lst == x)
            return lst;
        lst = x;
    }
}
ll Get(ll n)// 判断 n 是否是整数幂，返回一个底数 O(log^3n)
{
	for(ll i = 2; i <= 64; ++i)
    {
		ll G = GetRoot(n, i);
		if(G == 1)
            return -1;
		if(dpow(G, i) == n)
            return G;
	}
	return -1;
}

using T = double;

struct node
{
    T a, b, c;
};
//获取球面上 n 个均分点
vector<node> getpoint(ll n)
{
    vector<node> p(n + 1);
    const T PI = acosl(-1.0);
    const T golden_angle = 2.39996322972865332; // 2*PI / phi^2
    for (int i = 0; i < n; ++i)
    {
        T y = 1.0 - (2.0 * i) / (n - 1.0);          // y从1到-1均匀分布
        T r = sqrt(1.0 - y * y);
        T theta = golden_angle * i;
        p[i + 1] = {r * cos(theta), y, r * sin(theta)};
    }
    return p;
}

ll cl(ll a,ll b) { return a / b + (a % b != 0 && (a > 0) == (b > 0)); }
ll fl(ll a,ll b) { return a / b - (a % b != 0 && (a > 0) != (b > 0)); }