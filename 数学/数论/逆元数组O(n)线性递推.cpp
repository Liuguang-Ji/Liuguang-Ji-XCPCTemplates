//模板https://www.luogu.com.cn/problem/P3811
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

ll inv[N];
void solve()
{
    ll n, p;
    cin >> n >> p;
    inv[1] = 1;
    for(int i = 2; i <= n; ++i)
        inv[i] = (p - inv[p % i] * (p / i) % p);

    for(int i = 1; i <= n; ++i)
        cout << inv[i] << '\n';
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