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
    int tr[N][26];
    int fail[N];
    int idx = 0;
    void reset()//清空
    {
        for(int i = 0; i <= idx; ++i)
        {
            memset(tr[i], 0, sizeof(tr[i]));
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
    void build()
    {
        queue<int> q;
        q.push(0);
        while(!q.empty())
        {
            int x = q.front();
            q.pop();
            for(int i = 0; i < 26; ++i)
            {
                if(tr[x][i])
                {
                    int u = fail[x];
                    while(u && tr[u][i] == 0)
                        u = fail[u];
                    if(tr[u][i] && u != x)
                        fail[tr[x][i]] = tr[u][i];
                    q.push(tr[x][i]);
                }
            }
        }
    }
    vector<ll> count(string s)
    {
        vector<ll> ret(idx + 1, 0);
        int o = 0;
        for(int i = 1; i < s.size(); ++i)
        {
            int k = s[i] - 'a';
            while(o && tr[o][k] == 0)
                o = fail[o];
            if(tr[o][k])
                o = tr[o][k];
            int u = o;
            while(u)
            {
                ret[u]++;
                u = fail[u];
            }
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