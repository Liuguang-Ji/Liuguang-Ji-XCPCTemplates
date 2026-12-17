#include <bits/stdc++.h>
#include <assert.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const int N = 2e5 + 10;
const ll MOD = 998244353;
const ll INF = 0x3f3f3f3f3f3f3f3f;

template<class T = ll>
struct Fraction
{
    T a = 0, b = 1;

    Fraction(T _a = 0, T _b = 1) : a(_a), b(_b) 
    { assert(b != 0); T g = gcd(a, b); a /= g, b /= g; if(b < 0) a = -a, b = -b; }

    Fraction operator - () const { return Fraction(-a, b); }
    Fraction reciprocal() const { assert(a != 0); return Fraction(b, a); }
    friend Fraction operator + (const Fraction &x, const Fraction &y) { return Fraction(x.a * y.b + y.a * x.b, x.b * y.b); }
    friend Fraction operator - (const Fraction &x, const Fraction &y) { return x + (-y); }
    friend Fraction operator * (const Fraction &x, const Fraction &y) { return Fraction(x.a * y.a, x.b * y.b); }
    friend Fraction operator / (const Fraction &x, const Fraction &y) { return x * y.reciprocal(); }
    Fraction& operator += (const Fraction& x) { return *this = *this + x; }
    Fraction& operator -= (const Fraction& x) { return *this = *this - x; }
    Fraction& operator *= (const Fraction& x) { return *this = *this * x; }
    Fraction& operator /= (const Fraction& x) { return *this = *this / x; }
    friend bool operator == (const Fraction &x, const Fraction &y) { return x.a == y.a && x.b == y.b; }
    friend bool operator < (const Fraction &x, const Fraction &y) { return (lll)x.a * y.b < (lll)y.a * x.b; }
    friend bool operator > (const Fraction &x, const Fraction &y) { return (lll)x.a * y.b > (lll)y.a * x.b; }
    friend ostream & operator << (ostream &os, const Fraction &x) { return os << x.a << " " << x.b; }
};

void solve()
{
    Fraction a(1, -2);
    Fraction b(2, 3);
    cout << (a / b) << '\n';
    //b = -b;
   // cout << b.a << " " << b.b << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
  //  cin >> _;
    while(_--)
        solve();
    return 0;
}