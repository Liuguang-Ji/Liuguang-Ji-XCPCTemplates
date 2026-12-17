#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 5e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll minp[N], phi[N], mu[N], d[N], minexp[N];
vector<ll> pr;
bitset<N> isnpr;

void EulerSieve(ll n)
{
    isnpr.reset();
    pr.clear();
    isnpr[0] = isnpr[1] = phi[1] = mu[1] = d[1] = 1;
    minexp[1] = 0;
    for(ll i = 2; i <= n; ++i)
    {
        if(isnpr[i] == 0)
            pr.push_back(i), mu[i] = -1, phi[i] = i - 1, minp[i] = i, d[i] = 2, minexp[i] = 1;
        for(ll j = 0; j < pr.size() && pr[j] * i <= n; ++j)
        {
            isnpr[i * pr[j]] = 1;
            minp[i * pr[j]] = pr[j];
            if(i % pr[j] == 0)
            {
                phi[i * pr[j]] = phi[i] * pr[j];
                minexp[i * pr[j]] = minexp[i] + 1;
                d[i * pr[j]] = d[i] / (minexp[i] + 1) * (minexp[i * pr[j]] + 1);
                mu[i * pr[j]] = 0;
                break;
            }
            phi[i * pr[j]] = phi[i] * phi[pr[j]];
            mu[i * pr[j]] = -mu[i];
            d[i * pr[j]] = d[i] * 2;
            minexp[i * pr[j]] = 1;
        }
    }
}