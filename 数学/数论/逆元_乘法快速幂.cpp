/*
快速幂模板
https://www.starrycoding.com/problem/66
https://www.luogu.com.cn/problem/P1226
逆元模板
https://www.starrycoding.com/problem/44
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pii;
const int N = 2e5 + 10;
const ll MOD = 1e9 + 7;

ll p[N];

ll fpow(ll a, ll b, ll mod = MOD)
{
    ll ret = 1;
    while(b)
    {
        if(b & 1)
            ret = ret * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ret % mod;
}
ll Inv(ll x, ll mod = MOD)
{
    return fpow(x, mod - 2, mod);
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    return 0;
}