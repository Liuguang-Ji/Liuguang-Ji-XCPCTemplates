/*
SC模板https://www.starrycoding.com/problem/119
LG模板https://www.luogu.com.cn/problem/P3375
返回每一个能匹配的首位置，最后输出 pit 数组，注意格式小不同
*/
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

vector<int> getpi(string str)//获取pi数组
{
    vector<int> pi(str.size() + 1, 0);
    pi[0] = -1;
    for(int i = 2, j = 0; i <= str.size(); ++i)
    {
        while (j && str[j + 1] != str[i])
            j = pi[j];
        if (str[j + 1] == str[i])
            ++j;
        pi[i] = j;
    }
    return pi;
}
vector<int> kmp(string s, string t)//进行kmp
{
    int m = t.size();
    string str = t + s;
    vector<int> pi = getpi(str);
    vector<int> ret;
    for(int i = m; i < str.size(); ++i)
        if(pi[i] == m - 1)
            ret.push_back(i - 2 * m + 2);
    return ret;
}
void solve()
{
    string s, t;
    cin >> s >> t;
    s = "_" + s;
    t = "#" + t;
    vector<int> ans = kmp(s, t);
    for(const auto & p : ans)
        cout << p << "\n";
    vector<int> pi = getpi(t);
    for(int i = 1; i < t.size(); ++i)
        cout << pi[i] << " ";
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