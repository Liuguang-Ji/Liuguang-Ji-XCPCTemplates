//https://www.luogu.com.cn/problem/P5357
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

struct ACAM//AC自动机
{
    int tr[N][26], mp[N][26];
    int fail[N];
    int idx = 0;
    void reset()//清空
    {
        for(int i = 0; i <= idx; ++i)
        {
            memset(tr[i], 0, sizeof(tr[i]));
            memset(mp[i], 0, sizeof(mp[i]));
            fail[i] = 0;
        }
        idx = 0;
    }
    int insert(string s)//插入字符串，返回终节点编号
    {
        int o = 0;
        for(int i = 0; i < s.size(); ++i)
        {
            int u = s[i] - 'a';
            if(tr[o][u] == 0)
                tr[o][u] = ++idx;
            o = tr[o][u];
        }
        return o;
    }
    void build()//建立fail指针数组
    {
        queue<int> q;
        q.push(0);
        while(!q.empty())
        {
            int x = q.front();
            q.pop();
            for(int i = 0; i < 26; ++i)
            {
                int u = fail[x];
                if(tr[x][i])
                {
                    fail[tr[x][i]] = mp[u][i];
                    mp[x][i] = tr[x][i];
                    q.push(tr[x][i]);
                }
                else
                    mp[x][i] = mp[u][i];
            }
        }
    }
    vector<ll> count(string s)//计算给定文本串的对应匹配数
    {
        vector<ll> ret(idx + 1, 0);
        int o = 0;
        for(int i = 1; i < s.size(); ++i)
        {
            int k = s[i] - 'a';
            if(k < 0 || k > 25)
            {
                o = 0;
                continue;
            }
            o = mp[o][k];
            ret[o]++;
        }
        vector<int> ind(idx + 1, 0);
        for(int i = 1; i <= idx; ++i)
            ind[fail[i]]++;
        queue<int> q;
        for(int i = 0; i <= idx; ++i)
            if(ind[i] == 0)
                q.push(i);
        while(q.size())
        {
            int x = q.front();
            q.pop();
            ind[fail[x]]--;
            ret[fail[x]] += ret[x];
            if(ind[fail[x]] == 0)
                q.push(fail[x]);
        }
        return ret;
    }
}ac;
string a[N];
ll cnt[N];
void Init()
{

}
void solve()
{
    ll n;
    cin >> n;
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
    for(int i = 1; i <= n; ++i)
        cnt[i] = ac.insert(a[i]);
    string s;
    cin >> s;
    s = '#' + s;
    ac.build();
    vector<ll> ans = ac.count(s);
    for(int i = 1; i <= n; ++i)
        cout << ans[cnt[i]] << "\n";
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    Init();
    int _ = 1;
    //cin >> _;
    while(_--)
        solve();
    return 0;
}