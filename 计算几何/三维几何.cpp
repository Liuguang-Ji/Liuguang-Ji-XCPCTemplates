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

const double eps = 1e-8;
//const int eps = 0;
using T = long double;
constexpr T PI = 3.1415926535897932384l;

int sgn(T x)
{
    // 三态比较：>EPS 返回 1，<-EPS 返回 -1，否则 0
    if(x > eps) 
        return 1;
    if(x < -eps)
        return -1;
    return 0;
}
int dcmp(T x, T y) 
{
    // 自适应比较：允许相对/绝对误差
    const T diff = x - y;
    if (abs(diff) <= eps * max(1.0L, max(abs(x), abs(y))))
        return 0;
    return diff < 0 ? -1 : 1;
}
T clamp_pm1(T v)
{
    // 将值夹到 [-1, 1]，避免 acos/asin 出现 NaN
    if(v < -1.0L)
        return -1.0L;
    if(v >  1.0L)
        return  1.0L;
    return v;
}
T safe_sqrt(T x) 
{
    // 对 -1e-18 这类“负零”先截断为 0 再开方
    return x <= 0 ? 0 : sqrtl(x);
}

T clampT(T x, T lo, T hi) 
{
    // 将 x 夹到 [lo, hi]
    if(x < lo)
        return lo;
    if(x > hi)
        return hi;
    return x;
}

struct Point3 
{
    T x { 0 }, y { 0 }, z { 0 };

    // 向量代数运算
    friend bool operator == (const Point3 & a, const Point3 & b) 
    { return abs(a.x - b.x) <= eps && abs(a.y - b.y) <= eps && abs(a.z - b.z) <= eps; }
    friend Point3 operator + (const Point3 & a, const Point3 & b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
    friend Point3 operator - (const Point3 & a, const Point3 & b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
    
    friend Point3 operator * (const Point3 a, T k) { return {a.x * k, a.y * k, a.z * k}; }
    friend Point3 operator * (T k, const Point3 a) { return {a.x * k, a.y * k, a.z * k}; }
    friend Point3 operator / (const Point3 a, T k) { return {a.x / k, a.y / k, a.z / k }; }
    friend T operator * (const Point3 & a, const Point3 & b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    friend Point3 operator ^ (const Point3 & a, const Point3 & b) 
    { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; };
    Point3 operator - () const { return {-x, -y, -z}; }
    // 范数、距离
    T len2() const { return (*this) * (*this); }
    T len()  const { return sqrtl(len2()); }
    T dis2(const Point3 & a) const { return (a - *this).len2(); }
    T dis (const Point3 & a) const { return sqrtl(dis2(a)); }
};

T Angle(const Point3 & a, const Point3 & b)
{
    // 向量夹角（返回 [0, π]）。若含零向量，按 0 处理。
    const T la = a.len(), lb = b.len();
    if (la <= eps || lb <= eps)
        return 0;
    const T c = clamp_pm1((a * b) / (la * lb));
    return acosl(c);
}