//https://www.luogu.com.cn/problem/P4213
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 5e6 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

bitset<N> vis;
vector<ll> pr;
ll mu[N], phi[N], premu[N], prephi[N];

const ll IDX = 5e6;
unordered_map<ll, ll> mpmu, mpphi;

void EulerSieve(ll n)
{
    vis.reset();
    pr.clear();
    vis[0] = vis[1] = 1, mu[1] = phi[1] = 1;
    for(ll i = 2; i <= n; ++i)
    {
        if(!vis[i])
        {
            pr.push_back(i);
            mu[i] = -1;
            phi[i] = i - 1;
        }
        for(int j = 0; j < pr.size() && i * pr[j] <= n; ++j)
        {
            vis[i * pr[j]] = 1;
            if(i % pr[j] == 0)
            {
                phi[i * pr[j]] = phi[i] * pr[j];
                mu[i * pr[j]] = 0;
                break;
            }
            mu[i * pr[j]] = -mu[i];
            phi[i * pr[j]] = phi[i] * phi[pr[j]];
        }
    }
}
ll DuSieve_mu(ll n)
{
    if(n <= IDX)
        return premu[n];
    if(mpmu.find(n) != mpmu.end())
        return mpmu[n];
    ll ret = 0;
    for(ll l = 2, r; l <= n; l = r + 1)
    {
        r = n / (n / l);
        ret += (r - l + 1) * DuSieve_mu(n / l);
    }
    return mpmu[n] = 1 - ret;
}
ll DuSieve_phi(ll n)
{
    if(n <= IDX)
        return prephi[n];
    if(mpphi.find(n) != mpphi.end())
        return mpphi[n];
    ll ret = 0;
    for(ll l = 2, r; l <= n; l = r + 1)
    {
        r = n / (n / l);
        ret += (r - l + 1) * DuSieve_phi(n / l);
    }
    return mpphi[n] = n * (n + 1) / 2 - ret;
}
void Init()
{
    EulerSieve(IDX);
    for(ll i = 1; i <= IDX; ++i)
    {
        premu[i] = premu[i - 1] + mu[i];
        prephi[i] = prephi[i - 1] + phi[i];
    }
}
void solve()
{
    ll n;
    cin >> n;
    cout << DuSieve_phi(n) << " " << DuSieve_mu(n) << '\n';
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