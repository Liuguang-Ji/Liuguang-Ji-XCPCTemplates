//https://www.luogu.com.cn/problem/P8306
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e6 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

struct Trie//字典树
{
    int tr[N][80];//记录数字 + 大小写字母
    ll pre[N], ed[N];//分别记录前缀字符串和整个字符串出现次数
    int idx = 0;
    void reset()//清空
    {
        for(int i = 0; i <= idx; ++i)
        {
            memset(tr[i], 0, sizeof(tr[i]));
            pre[i] = 0, ed[i] = 0;
        }
        idx = 0;
    }
    ll countPre(string s)//查询前缀出现次数
    {
        int o = 0;
        for(int i = 0; i < s.size(); ++i)
        {
            int u = s[i] - '0';
            if(tr[o][u])
                o = tr[o][u];
            else
                return 0;
        }
        return pre[o];
    }
    ll count(string s)//计算字符串出现次数
    {
        int o = 0;
        for(int i = 0; i < s.size(); ++i)
        {
            int u = s[i] - '0';
            if(tr[o][u])
                o = tr[o][u];
            else
                return 0;
        }
        return ed[o];
    }
    void insert(string s)//插入字符串
    {
        int o = 0;
        pre[o]++;
        for(int i = 0; i < s.size(); ++i)
        {
            int u = s[i] - '0';
            if(tr[o][u] == 0)
                tr[o][u] = ++idx;
            o = tr[o][u], pre[o]++;
        }
        ed[o]++;
    }
    bool erase(string s)//删除
    {
        if(s.size() == 0 && count(s) == 0)
            return false;
        int o = 0;
        pre[o]--;
        for(int i = 0; i < s.size(); ++i)
        {
            int u = s[i] - '0';
            o = tr[o][u], pre[o]--;
        }
        ed[o]--;
        return true;
    }
}T;
void Init()
{

}
void solve()
{
    T.reset();
    ll n, m;
    cin >> n >> m;
    for(int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        T.insert(s);
    }
    for(int i = 1; i <= m; ++i)
    {
        string s;
        cin >> s;
        cout << T.countPre(s) << '\n';
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    Init();
    int _ = 1;
    cin >> _;
    while(_--)
        solve();
    return 0;
}