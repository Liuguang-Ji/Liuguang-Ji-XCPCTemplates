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

template<class T>
struct Complex
{
    T rel, img;

    Complex() {}
    Complex(T x, T y) : rel(x), img(y) {}
    friend Complex operator + (const Complex & x, const Complex & y) { return {x.rel + y.rel, x.img + y.img}; }
    friend Complex operator - (const Complex & x, const Complex & y) { return {x.rel - y.rel, x.img - y.img}; }
    friend Complex operator * (const Complex & x, const Complex & y) { return {x.rel * y.rel - x.img * y.img, x.rel * y.img + x.img * y.rel}; }
    friend Complex operator / (const Complex & x, const Complex & y)
    {
        assert(y.rel != 0 || y.img != 0);
        T rel = (x.rel * y.rel + x.img * y.img) / (y.rel * y.rel + y.img * y.img);
        T img = (-x.rel * y.img + x.img * y.rel) / (y.rel * y.rel + y.img * y.img);
        return {rel, img};
    }
    Complex& operator = (const Complex & other)
    {
        rel = other.rel;
        img = other.img;
        return *this;
    }
    friend bool operator == (const Complex & x, const Complex & y) { return x.rel == y.rel && x.img == y.img; }
    friend bool operator != (const Complex & x, const Complex & y) { return x.rel != y.rel || x.img != y.img; }
    Complex& operator += (const Complex & other) { return (*this) = (*this) + other; }
    Complex& operator -= (const Complex & other) { return (*this) = (*this) - other; }
    Complex& operator *= (const Complex & other) { return (*this) = (*this) * other; }
    Complex& operator /= (const Complex & other) { return (*this) = (*this) / other; }
};

void solve()
{
    Complex<double> a(3, 2), b(1, 1), c;
    c = a;
    cout << c.rel << " " << c.img << '\n';
    c = a + b;
    cout << c.rel << " " << c.img << '\n';
    c = a - b;
    cout << c.rel << " " << c.img << '\n';
    c = a * b;
    cout << c.rel << " " << c.img << '\n';
    c = a / b;
    cout << c.rel << " " << c.img << '\n';
    a /= b;
    cout << a.rel << " " << a.img << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while(_--)
        solve();
    return 0;
}