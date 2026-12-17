//https://www.luogu.com.cn/problem/P5410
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

vector<int> exKMP(string s)//s的不同后缀于s本身的LCP长度
{
    int n = s.size();
    vector<int> Z(n, 0);
    Z[1] = n - 1;
    int c = 1, r = 1;
    for(int i = 2; i < n; ++i)
    {
        if(i < r)
            Z[i] = min(r - i, Z[i - c + 1]);
        while(i + Z[i] < n && s[i + Z[i]] == s[1 + Z[i]])
            Z[i]++;
        if(i + Z[i] > r)
            r = i + Z[i], c = i;
    }
    return Z;
}
vector<int> exKMP(string s, string t)//s的不同后缀做下标与t的LCP
{
    int n = s.size(), m = t.size();
    vector<int> Z = exKMP(t);
    vector<int> E(n, 0);

    int c = 1, r = 1;
    for(int i = 1; i < n; ++i)
    {
        if(i < r)
            E[i] = min(r - i, Z[i - c + 1]);
        while(i + E[i] < n && E[i] < m - 1 && s[i + E[i]] == t[1 + E[i]])
            E[i]++;
        if(i + E[i] > r)
            r = i + E[i], c = i;
    }
    return E;
}
void solve()
{
    string a, b;
    cin >> a >> b;
    a = "_" + a;
    b = "_" + b;
    vector<int> Z = exKMP(b);
    vector<int> E = exKMP(a, b);
    ll ans = 0;
    for(ll i = 1; i < b.size(); ++i)
        ans ^= i * (Z[i] + 1);
    cout << ans << '\n';
    ans = 0;
    for(ll i = 1; i < a.size(); ++i)
        ans ^= i * (E[i] + 1);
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