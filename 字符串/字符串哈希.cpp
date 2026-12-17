#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 1e7 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

static const ll mod1 = 1e9 + 7, mod2 = 1e9 + 9, base = 131; // 131 13331
struct hashv
{
    ll x = 0, y = 0;
    hashv() {};
    hashv(ll a, ll b) : x(a), y(b) {}
    hashv operator+(const hashv &b) const
    {
        ll c1 = x + b.x;
        if (c1 >= mod1)
            c1 -= mod1;
        ll c2 = y + b.y;
        if (c2 >= mod2)
            c2 -= mod2;
        return hashv(c1, c2);
    }
    hashv operator-(const hashv &b) const
    {
        ll c1 = x - b.x;
        if (c1 < 0)
            c1 += mod1;
        ll c2 = y - b.y;
        if (c2 < 0)
            c2 += mod2;
        return hashv(c1, c2);
    }
    hashv operator*(const hashv &b) const { return hashv(1ll * x * b.x % mod1, 1ll * y * b.y % mod2); }
    bool operator==(const hashv &b) const { return x == b.x && y == b.y; }
    bool operator<(const hashv &b) const { return x != b.x ? x < b.x : y < b.y; }
    void Lshift(ll b)
    {
        hashv a = {base, base};
        hashv res(1, 1);
        while (b)
        {
            if (b & 1)
                res = res * a;
            a = a * a;
            b >>= 1;
        }
        *this = *this * res;
    }
};

hashv indi_hashing(const string &s)
{ // 0-base
    ll n = s.size();
    hashv res;
    for (ll i = 1; i <= n; i++)
        res = res * hashv(base, base) + hashv(s[i - 1], s[i - 1]);
    return res;
}

struct hashing
{
    ll n;
    string s;
    vector<hashv> pw, h, hr;
    hashing(const string &str) : s(str)
    {
        n = s.size() - 1;
        pw.assign(n + 2, {1, 1});
        h.assign(n + 2, {0, 0});
        hr.assign(n + 3, {0, 0});
        for (ll i = 1; i <= n; i++)
            pw[i] = pw[i - 1] * hashv(base, base);
        for (ll i = 1; i <= n; i++)
            h[i] = h[i - 1] * hashv(base, base) + hashv(s[i], s[i]);
        for (ll i = n; i >= 1; i--)
            hr[i] = hr[i + 1] * hashv(base, base) + hashv(s[i], s[i]);
    }
    hashv get(ll l, ll r) { return h[r] - h[l - 1] * pw[r - l + 1]; }
    hashv get_rev(ll l, ll r) { return hr[l] - hr[r + 1] * pw[r - l + 1]; }
    ll lcp(ll l1, ll r1, ll l2, ll r2)
    {
        ll len = min(r1 - l1 + 1, r2 - l2 + 1);
        ll L = 0, R = len + 1;
        while (L + 1 < R)
        {
            ll mid = (L + R) / 2;
            if (get(l1, l1 + mid - 1) == get(l2, l2 + mid - 1))
                L = mid;
            else
                R = mid;
        }
        return L;
    }
    bool cmp(ll l1, ll r1, ll l2, ll r2)
    {
        ll len1 = r1 - l1 + 1;
        ll len2 = r2 - l2 + 1;
        ll same = lcp(l1, r1, l2, r2);
        if (same == min(len1, len2))
            return len1 < len2;
        return s[l1 + same] < s[l2 + same];
    }
};
struct HashvHash
{
    size_t operator()(const hashv &h) const
    {
        auto h1 = std::hash<ll>{}(h.x);
        auto h2 = std::hash<ll>{}(h.y);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};
void solve()
{
    ll n;
    cin >> n;
    unordered_map<hashv, ll, HashvHash> mp;
    set<hashv> st;
    for (ll i = 1; i <= n; i++)
    {
        string s;
        cin >> s;
        st.insert(indi_hashing(s));
    }
    cout << st.size();
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout << fixed << setprecision(10);
    int _ = 1;
  //  cin >> _;
    while(_--)
        solve();
    return 0;
}