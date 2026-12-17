//模板https://www.luogu.com.cn/problem/P8671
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

void solve()
{
    ll n, k;
    cin >> n >> k;
    ll ans = 1;
    for(int i = 2; i <= n; ++i)
        ans = (ans + k - 1) % i + 1;
    cout << ans << '\n';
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
//有一个加强问题是每一轮计数是变量（例如存在数组中），事实上把公式的k改为变量就行