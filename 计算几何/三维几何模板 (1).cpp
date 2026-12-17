#pragma once
// -------------------------------------------------------------------------------------
// 3D Geometry Competitive Template (Styled & Documented)
// -------------------------------------------------------------------------------------
// 保留竞赛习惯宏：#define int long long 与 #define T long double
// - 目标：一份可直接在算法竞赛中粘贴使用的 3D 几何“万金油”板子
// - 风格：统一空格与缩进，二元运算符两侧留空格（如 a - b, x * y）
// - 数值：默认使用 long double，所有三角/开方均做 NaN 防护
// - 覆盖：点/线/面/球/圆/三角形、射线/线段相交、截面重建、平面凸包、应急 3D 凸包等
// - 注释：每个函数给出用途、参数、返回值、边界/退化与复杂度（如有）
// -------------------------------------------------------------------------------------
// 依赖：<bits/stdc++.h> 可在你的主文件中包含；此处仅作为头文件使用。
// -------------------------------------------------------------------------------------

#include <cmath>
#include <vector>
#include <array>
#include <algorithm>
#include <numeric>
#include <unordered_map>

using std::array;
using std::pair;
using std::vector;
using std::size_t;

// ===================== 竞赛宏（按你的习惯保留） =====================
#define int long long
#define T   long double

// ===================== 常量与数值工具 =====================
static const T EPS = 1e-12L;     // 主 EPS：针对 long double，若数据量级很大可相对化处理
static const T PI  = acosl(-1.0L);

inline int sgn(T x) {
    // 三态比较：>EPS 返回 1，<-EPS 返回 -1，否则 0
    if (x > EPS) return 1;
    if (x < -EPS) return -1;
    return 0;
}

inline int dcmp(T x, T y) {
    // 自适应比较：允许相对/绝对误差
    const T diff = x - y;
    if (fabsl(diff) <= EPS * std::max<T>(1.0L, std::max(fabsl(x), fabsl(y)))) return 0;
    return diff < 0 ? -1 : 1;
}

inline T clamp_pm1(T v) {
    // 将值夹到 [-1, 1]，避免 acos/asin 出现 NaN
    if (v < -1.0L) return -1.0L;
    if (v >  1.0L) return  1.0L;
    return v;
}

inline T safe_sqrt(T x) {
    // 对 -1e-18 这类“负零”先截断为 0 再开方
    return x <= 0 ? 0 : sqrtl(x);
}

inline T clampT(T x, T lo, T hi) {
    // 将 x 夹到 [lo, hi]
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

// ===================== 基本结构：点 / 直线 / 线段 / 射线 / 平面 =====================
struct Point3 {
    T x { 0 }, y { 0 }, z { 0 };

    // --- 算子：保持两侧空格，易读 ---
    bool operator == (const Point3 & a) const {
        return fabsl(x - a.x) <= EPS && fabsl(y - a.y) <= EPS && fabsl(z - a.z) <= EPS;
    }
    Point3 operator + (const Point3 & a) const { return { x + a.x, y + a.y, z + a.z }; }
    Point3 operator - (const Point3 & a) const { return { x - a.x, y - a.y, z - a.z }; }
    Point3 operator - () const { return { -x, -y, -z }; }
    Point3 operator * (T k) const { return { x * k, y * k, z * k }; }
    Point3 operator / (T k) const { return { x / k, y / k, z / k }; }

    // 点积：按你的习惯重载 *
    T operator * (const Point3 & a) const { return x * a.x + y * a.y + z * a.z; }

    // 范数、距离
    T len2() const { return (*this) * (*this); }
    T len()  const { return sqrtl(len2()); }
    T dis2(const Point3 & a) const { return (a - *this).len2(); }
    T dis (const Point3 & a) const { return sqrtl(dis2(a)); }
};
inline Point3 operator * (T k, const Point3 & p) { return p * k; }
inline T      Dot(const Point3 & a, const Point3 & b) { return a * b; }
inline Point3 Cross(const Point3 & a, const Point3 & b) {
    return { a.y * b.z - a.z * b.y,
             a.z * b.x - a.x * b.z,
             a.x * b.y - a.y * b.x };
}

inline T Angle(const Point3 & a, const Point3 & b) {
    // 向量夹角（返回 [0, π]）。若含零向量，按 0 处理。
    const T la = a.len(), lb = b.len();
    if (la <= EPS || lb <= EPS) return 0;
    const T c = clamp_pm1((a * b) / (la * lb));
    return acosl(c);
}

struct Line3 { Point3 p1, p2; };             // 无限直线：过 p1, p2 (p1 != p2)
using Segment3 = Line3;                       // 线段：同结构，参数 t ∈ [0, 1]
struct Ray3 { Point3 o, d; };                 // 射线：o + t * d, t >= 0

inline Point3 dir(const Line3 & L) { return L.p2 - L.p1; }

inline bool point_on_line(const Point3 & p, const Line3 & L) {
    // 点在直线上（无限延长）：(p1 - p) × (p2 - p) 的长度为 0
    const T num = Cross(L.p1 - p, L.p2 - p).len();
    const T den = (L.p1 - p).len() * (L.p2 - p).len();
    return safe_sqrt(num * num) <= EPS * den;
}

inline bool point_on_segment(const Point3 & p, const Segment3 & S) {
    // 点在线段上：共线 + 投影参数在 [0,1]
    if (!point_on_line(p, S)) return false;
    return sgn((p - S.p1) * (S.p2 - S.p1)) >= 0 && sgn((p - S.p2) * (S.p1 - S.p2)) >= 0;
}

inline T Dis_point_line(Point3 p, Line3 L) {
    // 点到直线距离：| (p - p1) × (p2 - p1) | / |p2 - p1|
    return Cross(L.p2 - L.p1, p - L.p1).len() / L.p1.dis(L.p2);
}

inline Point3 Point_line_proj(Point3 p, Line3 L) {
    // 点在直线上的投影：p1 + d * ( (p - p1)·d / |d|^2 )
    const Point3 d = L.p2 - L.p1;
    const T k = (d * (p - L.p1)) / d.len2();
    return L.p1 + d * k;
}

inline T Dis_point_seg(Point3 p, Segment3 S) {
    // 点到线段最短距离：投影若不在段内，取端点最小距离
    if (sgn((p - S.p1) * (S.p2 - S.p1)) < 0 || sgn((p - S.p2) * (S.p1 - S.p2)) < 0)
        return std::min(p.dis(S.p1), p.dis(S.p2));
    return Dis_point_line(p, S);
}

struct Plane {
    // 用三点定义平面（需不共线）。
    Point3 p1, p2, p3;

    bool valid() const { return Cross(p2 - p1, p3 - p1).len() > EPS; }

    Point3 unit_normal() const {
        // 返回单位法向量（调用前需 valid()）
        const Point3 n = Cross(p2 - p1, p3 - p1);
        return n / n.len();
    }

    T signed_distance(const Point3 & p) const {
        // 有符号距离（朝向由法向决定）
        const Point3 n = unit_normal();
        return n * (p - p1);
    }

    T distance(const Point3 & p) const {
        // 绝对距离
        return fabsl(signed_distance(p));
    }

    Point3 project(const Point3 & p) const {
        // p 在该平面上的正交投影
        const Point3 n = unit_normal();
        return p - n * (n * (p - p1));
    }

    // 兼容旧接口：get_dis == signed_distance
    T get_dis(const Point3 & p) const { return signed_distance(p); }
};

inline Point3 pvec(Point3 A, Point3 B, Point3 C) { return Cross(B - A, C - A); }
inline Point3 pvec(Plane f) { return Cross(f.p2 - f.p1, f.p3 - f.p1); }

inline bool coplanar(Point3 A, Point3 B, Point3 C, Point3 D) {
    // 四点共面：(D - A) · ((B - A) × (C - A)) == 0
    return sgn(pvec(A, B, C) * (D - A)) == 0;
}

inline bool parallel(Plane f1, Plane f2) {
    // 两平面平行：法向叉积为 0
    return Cross(pvec(f1), pvec(f2)).len() < EPS;
}

inline bool vertical(Plane f1, Plane f2) {
    // 两平面垂直：法向点积为 0
    return sgn(pvec(f1) * pvec(f2)) == 0;
}

inline bool plane_from_point_normal(const Point3 & p, Point3 n, Plane & out) {
    // 通过点 p 与法向 n（可非单位）构造平面；返回是否成功（n 非零）
    if (n.len() <= EPS) return false;
    Point3 a = fabsl(n.x) > fabsl(n.y) ? Point3{ -n.z, 0, n.x } : Point3{ 0, n.z, -n.y };
    if (a.len() <= EPS) a = { 1, 0, 0 };
    const Point3 u = Cross(n, a);
    if (u.len() <= EPS) return false;
    out = Plane{ p, p + u, p + Cross(n, u) };
    return out.valid();
}

inline int Line_cross_plane(Line3 u, Plane f, Point3 & p) {
    // 直线与平面相交：返回 -1 共面；0 平行不交；1 唯一交点（写入 p）
    if (!f.valid()) return 0;
    const Point3 n = pvec(f);
    const Point3 d = u.p2 - u.p1;
    const T denom = n * d;
    if (sgn(denom) == 0) {
        if (sgn(n * (u.p1 - f.p1)) == 0) return -1;
        return 0;
    }
    const T t = (n * (f.p1 - u.p1)) / denom;
    p = u.p1 + d * t;
    return 1;
}

// ===================== 两直线/三直线确定平面 & 线线关系 =====================
inline bool coplanar_lines(const Line3 & L1, const Line3 & L2) {
    // 两直线共面：(P2 - P1) · (d1 × d2) == 0
    const Point3 d1 = dir(L1);
    const Point3 d2 = dir(L2);
    return sgn(Dot(L2.p1 - L1.p1, Cross(d1, d2))) == 0;
}

inline int plane_from_two_lines(const Line3 & A, const Line3 & B, Plane & out) {
    // 两直线确定平面：
    // 返回 1 唯一；0 异面；-1 重合；-2 退化
    if (A.p1 == A.p2) return -2;
    if (B.p1 == B.p2) return -2;
    const Point3 d1 = dir(A);
    const Point3 d2 = dir(B);
    const Point3 c  = Cross(d1, d2);
    if (c.len() > EPS) {
        if (!coplanar_lines(A, B)) return 0;
        out = Plane{ A.p1, A.p1 + d1, A.p1 + d2 };
        return 1;
    } else {
        const Point3 v = B.p1 - A.p1;
        if (Cross(v, d1).len() <= EPS) return -1;  // 重合
        out = Plane{ A.p1, A.p1 + d1, B.p1 };      // 平行不重合 → 唯一
        return 1;
    }
}

inline int plane_from_three_lines(const Line3 & L1, const Line3 & L2, const Line3 & L3, Plane & out) {
    // 三直线确定平面：
    // 返回 1 唯一；0 无；-1 无穷；-2 退化
    auto in_plane = [&](const Line3 & L, const Plane & P) { return P.distance(L.p1) <= EPS && P.distance(L.p2) <= EPS; };
    Plane tmp; int r;
    r = plane_from_two_lines(L1, L2, tmp);
    if (r == 1) { if (in_plane(L3, tmp)) { out = tmp; return 1; } else return 0; } if (r == -2) return -2;
    r = plane_from_two_lines(L1, L3, tmp);
    if (r == 1) { if (in_plane(L2, tmp)) { out = tmp; return 1; } else return 0; } if (r == -2) return -2;
    r = plane_from_two_lines(L2, L3, tmp);
    if (r == 1) { if (in_plane(L1, tmp)) { out = tmp; return 1; } else return 0; } if (r == -2) return -2;
    if (r == -1) return -1;
    return 0;
}

inline int closest_points_on_lines(const Line3 & L1, const Line3 & L2, Point3 & A, Point3 & B) {
    // 两直线最近点对（无限直线）。
    // 返回 1 正常；-1 某一条退化为点；-2 两条都退化为点。
    const Point3 p = L1.p1, q = L2.p1;
    const Point3 u = dir(L1), v = dir(L2), w = p - q;
    const T a = Dot(u, u), b = Dot(u, v), c = Dot(v, v), d = Dot(u, w), e = Dot(v, w);
    if (a <= EPS && c <= EPS) { A = p; B = q; return -2; }
    if (a <= EPS) { const T s = e / c; A = p; B = q + v * s; return -1; }
    if (c <= EPS) { const T t = -d / a; A = p + u * t; B = q; return -1; }
    const T D = a * c - b * b;
    T sc, tc;
    if (fabsl(D) <= EPS) { sc = 0; tc = e / c; }
    else { sc = (b * e - c * d) / D; tc = (a * e - b * d) / D; }
    A = p + u * sc; B = q + v * tc; return 1;
}

inline T line_line_distance(const Line3 & L1, const Line3 & L2) {
    // 两直线最短距离
    Point3 A, B; (void)closest_points_on_lines(L1, L2, A, B);
    return (A - B).len();
}

inline int line_line_intersection(const Line3 & L1, const Line3 & L2, Point3 & p) {
    // 两直线相交测试（无限直线）。
    // 返回 1 唯一交点；0 不相交；-1 重合
    if (!coplanar_lines(L1, L2)) return 0;
    const Point3 u = dir(L1), v = dir(L2);
    if (Cross(u, v).len() <= EPS) {
        if (Cross(L2.p1 - L1.p1, u).len() <= EPS) return -1;  // 重合
        return 0;                                             // 平行不重合
    }
    Point3 A, B; (void)closest_points_on_lines(L1, L2, A, B);
    if ((A - B).len() <= EPS) { p = A; return 1; }
    return 0;
}

inline T clamp01(T t) { return t < 0 ? 0 : (t > 1 ? 1 : t); }

inline T segment_segment_distance(const Segment3 & S1, const Segment3 & S2, Point3 & SA, Point3 & SB) {
    // 两线段间最短距离，同时返回最近点 SA/SB。
    const Point3 p = S1.p1, q = S2.p1;
    const Point3 u = S1.p2 - S1.p1, v = S2.p2 - S2.p1, w = p - q;
    const T a = Dot(u, u), b = Dot(u, v), c = Dot(v, v), d = Dot(u, w), e = Dot(v, w);
    const T D = a * c - b * b;
    T sN, sD = D, tN, tD = D;
    if (a <= EPS && c <= EPS) { SA = p; SB = q; return (SA - SB).len(); }
    if (a <= EPS) { sN = 0; sD = 1; tN = e; tD = c; }
    else if (c <= EPS) { tN = 0; tD = 1; sN = -d; sD = a; }
    else {
        sN = (b * e - c * d);
        tN = (a * e - b * d);
        if (sN < 0) { sN = 0; tN = e; tD = c; }
        else if (sN > sD) { sN = sD; tN = e + b; tD = c; }
    }
    if (tN < 0) { tN = 0; if (-d < 0) sN = 0; else if (-d > a) sN = sD; else { sN = -d; sD = a; } }
    else if (tN > tD) { tN = tD; if ((-d + b) < 0) sN = 0; else if ((-d + b) > a) sN = sD; else { sN = (-d + b); sD = a; } }
    const T sc = (fabsl(sN) <= EPS ? 0 : sN / sD);
    const T tc = (fabsl(tN) <= EPS ? 0 : tN / tD);
    SA = p + u * sc; SB = q + v * tc;
    return (SA - SB).len();
}

// ===================== 平面-平面交线 & 夹角 =====================
inline int plane_plane_intersection(const Plane & P1, const Plane & P2, Line3 & L) {
    // 两平面交：返回 1 唯一交线；0 平行不同面；-1 重合
    if (!P1.valid() || !P2.valid()) return 0;
    const Point3 n1 = pvec(P1), n2 = pvec(P2), d = Cross(n1, n2);
    if (d.len() <= EPS) {
        if (sgn(Dot(n1, P2.p1 - P1.p1)) == 0) return -1;
        return 0;
    }
    const T c1 = Dot(n1, P1.p1), c2 = Dot(n2, P2.p1);
    const Point3 n2xd = Cross(n2, d), dxn1 = Cross(d, n1);
    const T denom = Dot(n1, n2xd);
    const Point3 point = (c1 * n2xd + c2 * dxn1) / denom;
    L = Line3{ point, point + d };
    return 1;
}

inline T angle_between_lines(const Line3 & L1, const Line3 & L2) {
    // 直线与直线夹角（[0, π]）
    const Point3 u = dir(L1), v = dir(L2);
    const T c = clamp_pm1(Dot(u, v) / (u.len() * v.len()));
    return acosl(c);
}

inline T angle_line_plane(const Line3 & L, const Plane & P) {
    // 直线与平面夹角（线与法向的余角）：返回 [0, π/2]
    const Point3 u = dir(L), n = P.unit_normal();
    T s = fabsl(Dot(u, n)) / (u.len()); s = clamp_pm1(s);
    return asinl(s);
}

inline T angle_between_planes(const Plane & P1, const Plane & P2) {
    // 平面与平面夹角（取锐角）：返回 [0, π/2]
    const Point3 n1 = P1.unit_normal(), n2 = P2.unit_normal();
    const T c = clamp_pm1(fabsl(Dot(n1, n2)));
    return acosl(c);
}

// ===================== AABB 快速判交 =====================
struct AABB { Point3 mn, mx; };

inline bool aabb_valid(const AABB & b) {
    return b.mn.x <= b.mx.x && b.mn.y <= b.mx.y && b.mn.z <= b.mx.z;
}

inline bool segment_aabb_intersect(const Segment3 & S, const AABB & B) {
    // Slab 法：线段与 AABB 判交（返回是否相交）
    const Point3 d = S.p2 - S.p1;  // 参数 t ∈ [0, 1]
    T tmin = 0, tmax = 1;

    auto upd = [&](T p, T q) {
        // p = d[i], q = (bound - S.p1[i])；p ≈ 0 视为平行，由其它维度约束
        if (fabsl(p) <= EPS) return true;
        const T t = q / p;
        if (p > 0) tmin = std::max(tmin, t); else tmax = std::min(tmax, t);
        return true;
    };

    for (int k = 0; k < 3; ++k) {
        const T Sp = (k == 0 ? S.p1.x : (k == 1 ? S.p1.y : S.p1.z));
        const T Sd = (k == 0 ? d.x    : (k == 1 ? d.y    : d.z));
        const T L  = (k == 0 ? B.mn.x : (k == 1 ? B.mn.y : B.mn.z));
        const T R  = (k == 0 ? B.mx.x : (k == 1 ? B.mx.y : B.mx.z));
        upd(Sd, L - Sp);
        upd(-Sd, Sp - R);
    }
    return tmin <= tmax + EPS;
}

inline bool ray_aabb_intersect(const Point3 & o, const Point3 & d, const AABB & B, T & t_hit) {
    // 射线与 AABB：返回是否命中，并给出最近 t >= 0
    T t1 = -1e100L, t2 = 1e100L;
    auto slab = [&](T oo, T dd, T mn, T mx) -> pair<T, T> {
        if (fabsl(dd) <= EPS) return (oo >= mn - EPS && oo <= mx + EPS) ? pair<T, T>{ -1e100L, 1e100L } : pair<T, T>{ 1, 0 };
        T a = (mn - oo) / dd, b = (mx - oo) / dd; if (a > b) std::swap(a, b); return { a, b };
    };
    auto sx = slab(o.x, d.x, B.mn.x, B.mx.x); t1 = std::max(t1, sx.first); t2 = std::min(t2, sx.second);
    auto sy = slab(o.y, d.y, B.mn.y, B.mx.y); t1 = std::max(t1, sy.first); t2 = std::min(t2, sy.second);
    auto sz = slab(o.z, d.z, B.mn.z, B.mx.z); t1 = std::max(t1, sz.first); t2 = std::min(t2, sz.second);
    if (t1 > t2 + EPS || t2 < 0) return false;
    t_hit = (t1 >= 0 ? t1 : t2);
    return true;
}

struct Sphere { Point3 c; T r; };

inline bool sphere_aabb_intersect(const Sphere & S, const AABB & B) {
    // 球与 AABB：最近点到盒子距离 ≤ r 则相交
    const Point3 q = { clampT(S.c.x, B.mn.x, B.mx.x),
                       clampT(S.c.y, B.mn.y, B.mx.y),
                       clampT(S.c.z, B.mn.z, B.mx.z) };
    return (q - S.c).len2() <= S.r * S.r + EPS;
}

// ===================== 三平面交点 =====================
inline bool plane_plane_plane_intersection(const Plane & P1, const Plane & P2, const Plane & P3, Point3 & X) {
    // 三个一般位置平面的唯一交点（若存在）
    const Point3 n1 = pvec(P1), n2 = pvec(P2), n3 = pvec(P3);
    const T d1 = Dot(n1, P1.p1), d2 = Dot(n2, P2.p1), d3 = Dot(n3, P3.p1);
    const Point3 n2xn3 = Cross(n2, n3), n3xn1 = Cross(n3, n1), n1xn2 = Cross(n1, n2);
    const T denom = Dot(n1, n2xn3);
    if (fabsl(denom) <= EPS) return false;  // 平行/共面 → 无唯一交点
    X = (d1 * n2xn3 + d2 * n3xn1 + d3 * n1xn2) / denom;
    return true;
}

// ===================== 三角形：面积 / 点包含 / 最近点 / 相交 =====================
struct Triangle { Point3 a, b, c; };

inline T triangle_area(const Triangle & t) {
    return 0.5L * Cross(t.b - t.a, t.c - t.a).len();
}

inline bool point_in_triangle(const Triangle & tr, const Point3 & p) {
    // 点在三角形（含边）内：同向法向 + 半平面测试
    const Point3 n = Cross(tr.b - tr.a, tr.c - tr.a);
    if (n.len() <= EPS) return false;  // 退化三角形
    const Point3 n1 = Cross(tr.b - tr.a, p - tr.a);
    const Point3 n2 = Cross(tr.c - tr.b, p - tr.b);
    const Point3 n3 = Cross(tr.a - tr.c, p - tr.c);
    if (Dot(n, n1) < -EPS || Dot(n, n2) < -EPS || Dot(n, n3) < -EPS) return false;
    return true;
}

inline pair<Point3, T> closest_point_on_triangle(const Triangle & tr, const Point3 & p) {
    // 点到三角形最近点（含边界）。引用 Ericson《Real-Time Collision Detection》套路。
    const Point3 A = tr.a, B = tr.b, C = tr.c;
    const Point3 AB = B - A, AC = C - A, AP = p - A;
    const T d1 = Dot(AB, AP), d2 = Dot(AC, AP);
    if (d1 <= 0 && d2 <= 0) return { A, (p - A).len() };

    const Point3 BP = p - B; const T d3 = Dot(AB, BP), d4 = Dot(AC, BP);
    if (d3 >= 0 && d4 <= d3) return { B, (p - B).len() };

    const T vc = d1 * d4 - d3 * d2;
    if (vc <= 0 && d1 >= 0 && d3 <= 0) {
        const T v = d1 / (d1 - d3); const Point3 Q = A + AB * v; return { Q, (p - Q).len() };
    }

    const Point3 CP = p - C; const T d5 = Dot(AB, CP), d6 = Dot(AC, CP);
    if (d6 >= 0 && d5 <= d6) return { C, (p - C).len() };

    const T vb = d5 * d2 - d1 * d6;
    if (vb <= 0 && d2 >= 0 && d6 <= 0) {
        const T w = d2 / (d2 - d6); const Point3 Q = A + AC * w; return { Q, (p - Q).len() };
    }

    const T va = d3 * d6 - d5 * d4;
    if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) {
        const Point3 BC = C - B; const T w = (d4 - d3) / ((d4 - d3) + (d5 - d6)); const Point3 Q = B + BC * w; return { Q, (p - Q).len() };
    }

    const Plane P { A, B, C }; const Point3 Q = P.project(p); return { Q, (p - Q).len() };
}

inline int ray_triangle_intersection(const Ray3 & R, const Triangle & tr, T & t, Point3 & P) {
    // 射线与三角形相交（Möller–Trumbore）。返回 0 不交 / 1 命中 (t >= 0)。
    static const T EPS_MT = 1e-12L;
    const Point3 e1 = tr.b - tr.a, e2 = tr.c - tr.a;
    const Point3 p  = Cross(R.d, e2);
    const T det = Dot(e1, p);
    if (fabsl(det) <= EPS_MT) return 0;  // 平行或共面
    const T inv = 1.0L / det;
    const Point3 s = R.o - tr.a;
    const T u = Dot(s, p) * inv; if (u < -EPS_MT || u > 1 + EPS_MT) return 0;
    const Point3 q = Cross(s, e1);
    const T v = Dot(R.d, q) * inv; if (v < -EPS_MT || u + v > 1 + EPS_MT) return 0;
    t = Dot(e2, q) * inv; if (t < -EPS_MT) return 0;
    P = R.o + R.d * t; return 1;
}

inline int segment_triangle_intersection(const Segment3 & S, const Triangle & tr, Point3 & P) {
    // 线段与三角形相交（命中点 P）。返回 0/1。
    const Ray3 R { S.p1, S.p2 - S.p1 };
    T t; if (!ray_triangle_intersection(R, tr, t, P)) return 0;
    const T seg2 = (S.p2 - S.p1).len2(); if (seg2 <= EPS) return 0;
    const T tt = Dot(P - S.p1, S.p2 - S.p1) / seg2;
    return (tt >= -EPS && tt <= 1 + EPS) ? 1 : 0;
}

inline int triangle_plane_intersection(const Triangle & tr, const Plane & P, Segment3 & out) {
    // 三角形与平面相交为线段：返回 1；共面返回 -1；不相交返回 0。
    const T d1 = P.signed_distance(tr.a);
    const T d2 = P.signed_distance(tr.b);
    const T d3 = P.signed_distance(tr.c);
    const int s1 = sgn(d1), s2 = sgn(d2), s3 = sgn(d3);
    if (s1 == 0 && s2 == 0 && s3 == 0) return -1;
    if ((s1 >= 0 && s2 >= 0 && s3 >= 0) || (s1 <= 0 && s2 <= 0 && s3 <= 0)) return 0;

    auto cut = [&](const Point3 & X, const Point3 & Y, T dx, T dy, Point3 & I, bool & ok) {
        if ((dx > 0 && dy > 0) || (dx < 0 && dy < 0)) { ok = false; return; }
        const T t = dx / (dx - dy); I = X + (Y - X) * t; ok = true;
    };

    Point3 I1, I2; bool ok1 = false, ok2 = false;
    cut(tr.a, tr.b, d1, d2, I1, ok1);
    cut(tr.b, tr.c, d2, d3, I2, ok2);
    if (!ok1) cut(tr.c, tr.a, d3, d1, I1, ok1);
    if (!ok2) cut(tr.c, tr.a, d3, d1, I2, ok2);
    if (ok1 && ok2) { out = Segment3{ I1, I2 }; return 1; }
    return 0;
}

// ===================== 多边形面积 / 网格体积 =====================
inline T polygon_area_on_plane(const vector<Point3> & poly) {
    // 共面多边形面积（无需显式投影）：0.5 * |Σ (Pi × P{i+1})|
    const int m = (int)poly.size(); if (m < 3) return 0;
    Point3 acc { 0, 0, 0 };
    for (int i = 0; i < m; ++i) acc = acc + Cross(poly[i], poly[(i + 1) % m]);
    return 0.5L * acc.len();
}

inline T signed_volume6(Point3 A, Point3 B, Point3 C, Point3 D) {
    // 四面体有向体积 ×6：Cross(B - A, C - A) · (D - A)
    return Cross(B - A, C - A) * (D - A);
}

inline T mesh_volume_from_triangles(const vector<Triangle> & faces) {
    // 三角网格体积（原点分解法；若面朝向不一致，取绝对值求和可自救）
    T V6 = 0;
    for (const auto & f : faces) V6 += signed_volume6({ 0, 0, 0 }, f.a, f.b, f.c);
    return fabsl(V6) / 6.0L;
}

// ===================== 射线 - 平面 / 球 =====================
inline int ray_plane_intersection(const Ray3 & R, const Plane & P, T & t, Point3 & I) {
    // 射线与平面：返回 -1 共面；0 平行不交；1 命中（t >= 0）
    const Point3 n = pvec(P);
    const T denom = Dot(n, R.d);
    if (sgn(denom) == 0) {
        if (sgn(Dot(n, R.o - P.p1)) == 0) return -1;
        return 0;
    }
    t = Dot(n, P.p1 - R.o) / denom;
    if (t < -EPS) return 0;
    I = R.o + R.d * t; return 1;
}

inline int ray_sphere_intersection(const Ray3 & R, const Sphere & S, array<Point3, 2> & pts) {
    // 射线与球：返回 0/1/2（仅 t >= 0 的解）
    const Point3 m = R.o - S.c;
    const T A = Dot(R.d, R.d);
    const T B = 2.0L * Dot(m, R.d);
    const T C = Dot(m, m) - S.r * S.r;
    if (fabsl(A) <= EPS) { if (C > EPS) return 0; pts[0] = R.o; return 1; }
    const T D = B * B - 4 * A * C; if (D < -EPS) return 0;
    if (fabsl(D) <= EPS) { const T t = (-B) / (2 * A); if (t < -EPS) return 0; pts[0] = R.o + R.d * t; return 1; }
    const T sD = safe_sqrt(D);
    const T t1 = (-B - sD) / (2 * A), t2 = (-B + sD) / (2 * A);
    int cnt = 0; if (t1 >= -EPS) pts[cnt++] = R.o + R.d * t1; if (t2 >= -EPS) pts[cnt++] = R.o + R.d * t2; return cnt;
}

// ===================== 球 / 圆（3D）及相关公式 =====================
struct Circle3 { Point3 c, n; T r; };  // n 需为单位法向

inline T sphere_surface_area(T R) { return 4.0L * PI * R * R; }
inline T sphere_volume(T R) { return (4.0L / 3.0L) * PI * R * R * R; }
inline T spherical_shell_volume(T Rout, T Rin) { return sphere_volume(Rout) - sphere_volume(Rin); }
inline T spherical_shell_surface_area_outer(T Rout) { return sphere_surface_area(Rout); }
inline T spherical_shell_surface_area_inner(T Rin)  { return sphere_surface_area(Rin);  }

inline int line_sphere_intersection(const Line3 & L, const Sphere & S, array<Point3, 2> & pts) {
    // 直线与球：返回 0/1/2（不限制参数范围）
    const Point3 p = L.p1, d = L.p2 - L.p1, m = p - S.c;
    const T A = Dot(d, d), B = 2.0L * Dot(m, d), C = Dot(m, m) - S.r * S.r;
    if (fabsl(A) <= EPS) { if (C > EPS) return 0; pts[0] = p; return 1; }
    const T D = B * B - 4 * A * C; if (D < -EPS) return 0;
    if (fabsl(D) <= EPS) { const T t = (-B) / (2 * A); pts[0] = p + d * t; return 1; }
    const T sqrtD = safe_sqrt(D);
    const T t1 = (-B - sqrtD) / (2 * A), t2 = (-B + sqrtD) / (2 * A);
    pts[0] = p + d * t1; pts[1] = p + d * t2; return 2;
}

inline int plane_sphere_intersection(const Plane & P, const Sphere & S, Circle3 & out) {
    // 平面与球相交：返回 1 圆；-1 相切（圆退化为点）；0 不相交
    if (!P.valid()) return 0;
    const T delta = P.signed_distance(S.c), ad = fabsl(delta);
    if (ad > S.r + EPS) return 0;
    const Point3 n = P.unit_normal();
    const Point3 cc = S.c - n * delta;                  // 球心到平面的投影
    const T rr = safe_sqrt(S.r * S.r - ad * ad);
    out = Circle3{ cc, n, rr };
    return (fabsl(rr) <= EPS ? -1 : 1);
}

inline T cap_area(T R, T h) { h = clampT(h, (T)0, (T)2 * R); return 2.0L * PI * R * h; }
inline T cap_volume(T R, T h) { h = clampT(h, (T)0, (T)2 * R); return PI * h * h * (R - h / 3.0L); }

inline pair<T, T> spherical_cap_on_normal_side(const Sphere & S, const Plane & P) {
    // 取“法向一侧”的球冠：delta = signed_distance(S.c)，h = clamp(R + delta, 0, 2R)
    const T delta = P.signed_distance(S.c);
    const T h = clampT(S.r + delta, (T)0, (T)2 * S.r);
    return { cap_area(S.r, h), cap_volume(S.r, h) };
}

inline pair<T, T> spherical_zone_between_parallel_planes(const Sphere & S, const Plane & P, const Plane & Q) {
    // 球带（两平行平面之间）：面积 = 2πR(h2 - h1)，体积 = Vcap(h2) - Vcap(h1)
    if (!parallel(P, Q)) return { 0, 0 };
    Point3 nP = P.unit_normal(), nQ = Q.unit_normal();
    Plane QQ = Q; if (Dot(nP, nQ) < 0) std::swap(QQ.p2, QQ.p3);  // 统一法向方向
    T h1 = clampT(S.r + P.signed_distance(S.c), (T)0, (T)2 * S.r);
    T h2 = clampT(S.r + QQ.signed_distance(S.c), (T)0, (T)2 * S.r);
    if (h2 < h1) std::swap(h1, h2);
    const T A = 2.0L * PI * S.r * (h2 - h1);
    const T V = cap_volume(S.r, h2) - cap_volume(S.r, h1);
    return { A, V };
}

inline int sphere_sphere_intersection_circle(const Sphere & A, const Sphere & B, Circle3 & out) {
    // 两球相交的交圆：返回 1 正常；0 不交；-1 包含；-2 重合
    const Point3 u = B.c - A.c; const T d = u.len();
    if (d <= EPS) { if (fabsl(A.r - B.r) <= EPS) return -2; return -1; }
    if (d > A.r + B.r + EPS) return 0;
    if (d < fabsl(A.r - B.r) - EPS) return -1;
    const Point3 n = u / d;
    const T x = (A.r * A.r - B.r * B.r + d * d) / (2 * d);
    T rho2 = A.r * A.r - x * x; if (rho2 < 0 && rho2 > -EPS) rho2 = 0; if (rho2 < 0) return 0;
    const Point3 center = A.c + n * x;
    out = Circle3{ center, n, safe_sqrt(rho2) };
    return (out.r <= EPS ? -1 : 1);
}

inline T sphere_sphere_intersection_volume(T r1, T r2, T d) {
    // 两球交体积闭式
    if (d >= r1 + r2 - EPS) return 0;
    if (d <= fabsl(r1 - r2) + EPS) return sphere_volume(std::min(r1, r2));
    const T term1 = (r1 + r2 - d);
    const T num = PI * term1 * term1 * (d * d + 2 * d * (r1 + r2) - 3 * (r1 - r2) * (r1 - r2));
    return num / (12.0L * d);
}
inline T sphere_sphere_intersection_volume(const Sphere & A, const Sphere & B) {
    return sphere_sphere_intersection_volume(A.r, B.r, (B.c - A.c).len());
}

inline int line_circle3_intersection(const Line3 & L, const Circle3 & C, array<Point3, 2> & out) {
    // 直线与空间圆（圆由圆心/半径/法向描述）相交：返回 0/1/2
    Plane P; (void)plane_from_point_normal(C.c, C.n, P);
    Point3 X; const int r = Line_cross_plane(L, P, X);
    if (r == 0) return 0;                    // 平行不交
    if (r == 1) {                             // 与平面仅一交点，最多与圆 1 点
        const T d2 = (X - C.c).len2();
        if (dcmp(d2, C.r * C.r) == 0) { out[0] = X; return 1; }
        return 0;
    }
    // r == -1：直线在圆平面内 → 平面内“线-圆”2 交/1 交/0 交
    const T d = Dis_point_line(C.c, L);
    if (d > C.r + EPS) return 0;
    Point3 u = dir(L); const T Llen = u.len(); if (Llen <= EPS) return 0; u = u / Llen;
    const Point3 H = Point_line_proj(C.c, L);
    if (dcmp(d, C.r) == 0) { out[0] = H; return 1; }
    const T off = safe_sqrt(C.r * C.r - d * d);
    out[0] = H - u * off; out[1] = H + u * off; return 2;
}

// ===================== 共面点的基底 / 2D 映射 / 极角排序 =====================
struct OrthoBasis { Point3 o, u, v, n; };

inline OrthoBasis make_plane_basis(const Plane & P) {
    OrthoBasis B; B.o = P.p1; B.n = P.unit_normal();
    Point3 a = fabsl(B.n.x) > fabsl(B.n.y) ? Point3{ -B.n.z, 0, B.n.x } : Point3{ 0, B.n.z, -B.n.y };
    if (a.len() <= EPS) a = { 1, 0, 0 };
    B.u = Cross(B.n, a); B.u = B.u / B.u.len();
    B.v = Cross(B.n, B.u);
    return B;
}

inline pair<T, T> to2D(const OrthoBasis & B, const Point3 & p) {
    const Point3 d = p - B.o; return { Dot(d, B.u), Dot(d, B.v) };
}

inline Point3 from2D(const OrthoBasis & B, T X, T Y) { return B.o + B.u * X + B.v * Y; }

inline void sort_coplanar_points_ccw(const Plane & P, vector<Point3> & pts) {
    // 将共面点按 CCW 顺序排序（相对质心的极角）
    if (pts.size() <= 2) return;
    const OrthoBasis B = make_plane_basis(P);
    vector<pair<T, T>> q(pts.size()); T cx = 0, cy = 0;
    for (size_t i = 0; i < pts.size(); ++i) { q[i] = to2D(B, pts[i]); cx += q[i].first; cy += q[i].second; }
    cx /= (T)pts.size(); cy /= (T)pts.size();
    auto ang = [&](const pair<T, T> & a) { return atan2l(a.second - cy, a.first - cx); };
    vector<int> id(pts.size()); std::iota(id.begin(), id.end(), 0);
    std::sort(id.begin(), id.end(), [&](int i, int j) {
        const T ai = ang(q[i]), aj = ang(q[j]);
        if (dcmp(ai, aj) != 0) return ai < aj;
        const T di = (q[i].first - cx) * (q[i].first - cx) + (q[i].second - cy) * (q[i].second - cy);
        const T dj = (q[j].first - cx) * (q[j].first - cx) + (q[j].second - cy) * (q[j].second - cy);
        return di < dj;
    });
    vector<Point3> tmp; tmp.reserve(pts.size()); for (int i : id) tmp.push_back(pts[i]); pts.swap(tmp);
}

// ===================== 平面凸包（共面点 → 2D Andrew → 回 3D） =====================
struct P2 { T x, y; };
inline int sgn2(T v) { return v > EPS ? 1 : (v < -EPS ? -1 : 0); }
inline T cross2(const P2 & a, const P2 & b, const P2 & c) { return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x); }

inline vector<Point3> plane_convex_hull(const vector<Point3> & pts3, const Plane & P) {
    // 若点数很少，直接返回；否则：3D→2D 后用 Andrew 单调链求凸包，再映回 3D
    if (pts3.size() <= 2) return pts3;
    const OrthoBasis B = make_plane_basis(P);
    vector<std::pair<P2, int>> a; a.reserve(pts3.size());
    for (int i = 0; i < (int)pts3.size(); ++i) { auto t = to2D(B, pts3[i]); a.push_back({ { t.first, t.second }, i }); }
    std::sort(a.begin(), a.end(), [&](auto & A, auto & B) { return dcmp(A.first.x, B.first.x) != 0 ? A.first.x < B.first.x : A.first.y < B.first.y; });
    a.erase(std::unique(a.begin(), a.end(), [&](auto & A, auto & B) { return fabsl(A.first.x - B.first.x) <= EPS && fabsl(A.first.y - B.first.y) <= EPS; }), a.end());
    if (a.size() <= 2) { vector<Point3> r; for (auto & e : a) r.push_back(pts3[e.second]); return r; }

    vector<int> st; st.reserve(a.size() * 2);
    auto push = [&](int idx) {
        while (st.size() >= 2) {
            const P2 A = a[st[st.size() - 2]].first, B2 = a[st.back()].first, C = a[idx].first;
            if (sgn2(cross2(A, B2, C)) <= 0) st.pop_back(); else break;
        }
        st.push_back(idx);
    };

    for (int i = 0; i < (int)a.size(); ++i) push(i);
    const int t = (int)st.size();
    for (int i = (int)a.size() - 2; i >= 0; --i) push(i);
    st.pop_back();

    vector<Point3> hull; hull.reserve(st.size());
    for (int id : st) hull.push_back(pts3[a[id].second]);
    return hull;
}

// ===================== 多边形按半空间裁剪（Sutherland–Hodgman in 3D） =====================
inline Point3 segment_plane_intersection_point(const Point3 & A, const Point3 & B, const Plane & H) {
    const T da = H.signed_distance(A), db = H.signed_distance(B);
    if (fabsl(da - db) <= EPS) return A;  // 退化兜底
    const T t = da / (da - db); return A + (B - A) * t;
}

inline vector<Point3> polygon_clip_by_halfspace(const vector<Point3> & poly, const Plane & H, bool keep_positive = true) {
    // 输入：共面多边形 poly；按平面 H 的一个半空间进行裁剪
    vector<Point3> ret; if (poly.empty()) return ret;
    auto inside = [&](const Point3 & X) { const T d = H.signed_distance(X); return keep_positive ? d >= -EPS : d <= EPS; };
    for (size_t i = 0; i < poly.size(); ++i) {
        const Point3 & A = poly[i];
        const Point3 & B = poly[(i + 1) % poly.size()];
        const bool inA = inside(A), inB = inside(B);
        if (inA && inB) { ret.push_back(B); }
        else if (inA && !inB) { ret.push_back(segment_plane_intersection_point(A, B, H)); }
        else if (!inA && inB) { ret.push_back(segment_plane_intersection_point(A, B, H)); ret.push_back(B); }
        else { /* out -> out */ }
    }
    // 去重 & 首尾合并
    if (!ret.empty()) {
        vector<Point3> tmp; tmp.reserve(ret.size());
        for (const auto & p : ret) {
            if (tmp.empty() || (p - tmp.back()).len() > 1e-12L) tmp.push_back(p);
        }
        if (tmp.size() >= 2 && (tmp.front() - tmp.back()).len() <= 1e-12L) tmp.pop_back();
        ret.swap(tmp);
    }
    return ret;
}

// ===================== 网格被平面“截一刀” → 截面多边形环（面积/周长） =====================
inline vector<Segment3> mesh_plane_cut_segments(const vector<Triangle> & faces, const Plane & P) {
    vector<Segment3> segs;
    for (const auto & f : faces) { Segment3 s; const int r = triangle_plane_intersection(f, P, s); if (r == 1) segs.push_back(s); }
    return segs;
}

inline vector<vector<Point3>> stitch_segments_to_loops(const vector<Segment3> & segs, T merge_eps = 1e-9L) {
    // 将一组边“拼接成”闭合轮廓（默认数据来自截面，通常可形成若干个环）
    struct Key { long long x, y, z; };
    struct Hash { size_t operator () (const Key & k) const { return std::hash<long long>()(k.x * 1315423911LL ^ k.y * 97531LL ^ k.z * 19260817LL); } };
    auto key = [&](const Point3 & p) { return Key{ llroundl(p.x / merge_eps), llroundl(p.y / merge_eps), llroundl(p.z / merge_eps) }; };
    auto eqp = [&](const Point3 & A, const Point3 & B) { return (A - B).len() <= merge_eps * 2; };

    std::unordered_map<Key, int, Hash> id;
    vector<Point3> pts; vector<vector<int>> adj;

    auto get = [&](const Point3 & p) {
        const Key K = key(p);
        auto it = id.find(K);
        if (it != id.end()) { if (eqp(pts[it->second], p)) return it->second; }
        const int idx = (int)pts.size(); id[K] = idx; pts.push_back(p); adj.push_back({}); return idx;
    };

    for (const auto & s : segs) {
        const int u = get(s.p1), v = get(s.p2);
        if (u == v) continue;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> vis(pts.size(), 0);
    vector<vector<Point3>> loops;

    for (int st = 0; st < (int)pts.size(); ++st) {
        if (vis[st] || adj[st].empty()) continue;
        vector<Point3> poly; poly.reserve(32);
        int u = st, prev = -1;
        while (true) {
            vis[u] = 1; poly.push_back(pts[u]);
            int nxt = -1; for (int w : adj[u]) if (w != prev) { nxt = w; break; }
            if (nxt == -1) break;  // 开放折线（理论不应发生）
            prev = u; u = nxt;
            if (u == st) { loops.push_back(poly); break; }
        }
    }
    return loops;
}

inline void mesh_plane_section(const vector<Triangle> & faces, const Plane & P,
                               vector<vector<Point3>> & loops, vector<T> & areas, vector<T> & perims) {
    // 网格与平面截面：输出各闭合轮廓 + 面积 + 周长
    const auto segs = mesh_plane_cut_segments(faces, P);
    loops = stitch_segments_to_loops(segs);
    areas.clear(); perims.clear();
    for (auto & poly : loops) {
        if (poly.size() < 3) { areas.push_back(0); perims.push_back(0); continue; }
        sort_coplanar_points_ccw(P, poly);
        areas.push_back(polygon_area_on_plane(poly));
        T L = 0; for (int i = 0; i < (int)poly.size(); ++i) L += poly[i].dis(poly[(i + 1) % poly.size()]);
        perims.push_back(L);
    }
}

// ===================== 外接：三角形外接圆心（3D）、四面体外接球 =====================
inline bool triangle_circumcenter(const Point3 & A, const Point3 & B, const Point3 & C, Point3 & O, T & R) {
    // 三角形的外接圆心（空间；三点不共线）
    const Point3 AB = B - A, AC = C - A, n = Cross(AB, AC);
    const T n2 = n.len2(); if (n2 <= EPS) return false;
    const Point3 num = (AB.len2() * Cross(AC, n)) + (AC.len2() * Cross(n, AB));
    O = A + num / (2 * n2);
    R = O.dis(A);
    return true;
}

inline bool tetra_circumsphere(const Point3 & A, const Point3 & B, const Point3 & C, const Point3 & D, Sphere & S) {
    // 四面体外接球（四点不共面）。利用三组垂直平分面求交点。
    auto plane_from_point_normal_local = [&](const Point3 & p, const Point3 & n) { Plane out; plane_from_point_normal(p, n, out); return out; };
    const Plane Pab = plane_from_point_normal_local((A + B) / 2.0L, B - A);
    const Plane Pac = plane_from_point_normal_local((A + C) / 2.0L, C - A);
    const Plane Pad = plane_from_point_normal_local((A + D) / 2.0L, D - A);
    Point3 O; if (!plane_plane_plane_intersection(Pab, Pac, Pad, O)) return false;
    S.c = O; S.r = O.dis(A); return true;
}

// ===================== 反射 & 二面角 =====================
inline Point3 reflect_point_about_plane(const Point3 & P, const Plane & Pl) {
    // 点关于平面镜像：P' = P - 2 * n * (n·(P - p1))，n 为单位法向
    const Point3 n = Pl.unit_normal();
    const T d = Dot(n, P - Pl.p1);
    return P - n * (2 * d);
}

inline T dihedral_angle_along_edge(const Point3 & A, const Point3 & B, const Point3 & C1, const Point3 & C2) {
    // 沿共享边 AB 的二面角（两相邻三角片 ABC1 与 ABC2，返回 [0, π]）
    Point3 n1 = Cross(B - A, C1 - A), n2 = Cross(B - A, C2 - A);
    if (n1.len() <= EPS || n2.len() <= EPS) return 0;
    n1 = n1 / n1.len(); n2 = n2 / n2.len();
    const Point3 e = (B - A) / (B - A).len();
    const T s = Dot(e, Cross(n1, n2));
    const T c = clamp_pm1(Dot(n1, n2));
    return fabsl(atan2l(s, c));
}

// ===================== 球面多边形面积（大圆边界） =====================
inline T spherical_polygon_area(const vector<Point3> & Pts, T R) {
    const int n = (int)Pts.size(); if (n < 3) return 0;
    vector<Point3> U(n);
    for (int i = 0; i < n; ++i) { const T L = Pts[i].len(); U[i] = (L <= EPS ? Pts[i] : Pts[i] / L); }
    auto tangent_dir = [&](const Point3 & from, const Point3 & at) {
        Point3 t = from - at * Dot(from, at); const T L = t.len(); return L <= EPS ? t : t / L;
    };
    T sum = 0;
    for (int i = 0; i < n; ++i) {
        const int i0 = (i - 1 + n) % n, i1 = i, i2 = (i + 1) % n;
        const Point3 t1 = tangent_dir(U[i0], U[i1]);
        const Point3 t2 = tangent_dir(U[i2], U[i1]);
        const T c = clamp_pm1(Dot(t1, t2));
        sum += acosl(c);
    }
    const T E = sum - (n - 2) * PI; // 球面超额
    return fabsl(E) * R * R;
}

// ===================== 经纬 ↔ 直角坐标 & 球面两点弧长 =====================
inline Point3 latlon_to_xyz(T lat_deg, T lon_deg, T r) {
    // 纬度 lat ∈ [-90, 90]，经度 lon ∈ [-180, 180]
    const T phi = lat_deg * PI / 180.0L;   // φ：纬
    const T lam = lon_deg * PI / 180.0L;   // λ：经
    return { r * cosl(phi) * cosl(lam), r * cosl(phi) * sinl(lam), r * sinl(phi) };
}

inline T Two_Point_Dis_Onball(Point3 p1, Point3 p2, T r) {
    // 球面两点的大圆距离：r * arccos( (p1·p2) / r^2 )
    const T t = clamp_pm1((p1 * p2) / (r * r));
    return r * acosl(t);
}

// ===================== 整数点的安全共线（可选） =====================
struct Point_int { int x, y, z; };
inline bool areCollinear(const Point_int & a, const Point_int & b, const Point_int & c) {
    // 用 128 位避免 1e9 量级溢出
    __int128 abx = (__int128)b.x - a.x, aby = (__int128)b.y - a.y, abz = (__int128)b.z - a.z;
    __int128 acx = (__int128)c.x - a.x, acy = (__int128)c.y - a.y, acz = (__int128)c.z - a.z;
    return (abx * acy == aby * acx) && (abx * acz == abz * acx) && (aby * acz == abz * acy);
}


// ===================== 结束 =====================
// 提示：
// 1) 三角函数前使用 clamp_pm1；sqrt 使用 safe_sqrt，避免 NaN。
// 2) 对所有“单位法向/单位方向”，请先做非零判断（已在函数内部处理）。
// 3) 输出精度：可在主程序中使用 std::fixed << std::setprecision(11)。

// 传入：起点 A、终点 B（任意尺度，函数内会单位化）、球半径 r、可接收球面距离 d（弧长单位）
// 返回：球面上可接收区域的面积
inline T flight_signal_area(Point3 A, Point3 B, T r, T d) {
    // --- 单位化 ---
    if (A.len() <= EPS || B.len() <= EPS) return 0;
    A = A / A.len(); B = B / B.len();

    // 最短大圆弧的中央角 a ∈ [0, π]
    const T a = acosl(clamp_pm1(Dot(A, B)));

    // 角半径 δ = d / r
    T delta = d / r;
    if (delta <= 0) return 0;
    if (delta >= PI) return 4.0L * PI * r * r;

    // 计算单位球面积 S(a, δ)
    auto unit_stadium_area = [&](T aa, T dd)->T {
        // 情况1：δ ≤ π/2，有闭式：S = 2 a sin δ + 2π (1 - cos δ)
        if (dd <= PI / 2 + 1e-15L) {
            return 2 * aa * sinl(dd) + 2 * PI * (1 - cosl(dd));
        }
        // 情况2：δ ≥ π，整球（前面已 return）
        // 情况3：π/2 < δ < π，用补集 S = 4π - S(a, π-δ)；若 2(π-δ) ≤ a 直接整球
        const T dd2 = PI - dd;
        if (2 * dd2 <= aa + 1e-15L) return 4 * PI;

        // 数值部分：计算 S_core(a, d)（d ≤ π/2 且 2d > a）的积分
        auto core = [&](T Aang, T Dang)->T {
            const T cd  = cosl(Dang);
            const T ca2 = cosl(Aang / 2);
            const T ratio = clamp_pm1(cd / std::max(ca2, (T)EPS));
            const T lb = asinl(ratio);                 // 下界纬度
            const int N = 1024;                        // Simpson 分段
            const T dphi = ((PI / 2) - lb) / N;

            auto integrand = [&](T phi)->T {
                const T sphi = sinl(phi);
                const T arg  = clamp_pm1(cd / std::max(sphi, (T)EPS));
                return (2 * acosl(arg) - Aang) * sphi; // (L(phi) - a) * sin phi
            };

            // 按原“正确代码”结构：ret 先放常数项，再做辛普森
            T ret = 2 * Dang - Aang;
            for (int i = 1; i < N; ++i) {
                const T phi = lb + dphi * i;
                const T cur = integrand(phi);
                ret += (i & 1) ? 4 * cur : 2 * cur;
            }
            ret *= dphi / 3;
            ret *= 2;
            return ret; // 就是 S(a, d)（单位球）
        };

        // 用补集
        return 4 * PI - core(aa, dd2);
    };

    const T unit_area = unit_stadium_area(a, delta);
    return unit_area * r * r; // 还原到半径 r 的球
}
/*
基础查询（O(1））
向量与角度：Dot/Cross/Angle；
距离：Dis_point_line/Dis_point_seg/line_line_distance；
投影与反射：Point_line_proj/Plane::project/reflect_point_about_plane；
共线/共面/平行/垂直判断：coplanar/parallel/vertical。

线/面/三角形相交
直线-平面：Line_cross_plane；平面-平面：plane_plane_intersection；
三平面交点：plane_plane_plane_intersection；
射线-三角形（Möller–Trumbore）：ray_triangle_intersection；线段-三角形：segment_triangle_intersection；
三角形-平面：triangle_plane_intersection。

球/圆相关
线-球/射线-球：line_sphere_intersection/ray_sphere_intersection；
平面-球（交圆）：plane_sphere_intersection；
两球交圆/交体积：sphere_sphere_intersection_circle/sphere_sphere_intersection_volume；
线-空间圆：line_circle3_intersection；球冠/球带面积体积：cap_area/cap_volume/spherical_zone_between_parallel_planes。

AABB 快速判交（碰撞/可视化常用）
线段/射线与 AABB：segment_aabb_intersect/ray_aabb_intersect；
球与 AABB：sphere_aabb_intersect。

三角网格处理（切片/体积/表面积）
网格体积：mesh_volume_from_triangles；
用平面切网格并输出截面环 + 面积/周长：mesh_plane_cut_segments → stitch_segments_to_loops → mesh_plane_section；
共面多边形面积：polygon_area_on_plane。

平面凸包（共面点）
任取平面基底做 3D→2D 映射，2D Andrew 求凸包再映回：make_plane_basis/to2D/plane_convex_hull。

球面几何
球面多边形（大圆边界）面积：spherical_polygon_area；
经纬↔直角坐标：latlon_to_xyz；两点球面距离：Two_Point_Dis_Onball；
二面角/折角：dihedral_angle_along_edge。

结合我上一条给你的 flight_signal_area 胶水函数，可直接解“地球表面加粗大圆弧的覆盖面积”（你那道航班接收区题）。

*/

#include <bits/stdc++.h>
using namespace std;

// 三维凸包模板
// 使用增量法构造，复杂度 O(n^2)
// 对于随机点集，期望复杂度 O(n log n)

using T = long long;  // 整数坐标
// using T = long double;  // 浮点数坐标

const T eps = 0;  // 整数用 0
// const T eps = 1e-8;  // 浮点数用 1e-8

// 三维点
struct Point3D {
    T x, y, z;
    int id = -1;

    Point3D() : x(0), y(0), z(0) {}
    Point3D(T x, T y, T z) : x(x), y(y), z(z) {}

    bool operator==(const Point3D &a) const {
        return abs(x - a.x) <= eps && abs(y - a.y) <= eps && abs(z - a.z) <= eps;
    }

    bool operator<(const Point3D &a) const {
        if (abs(x - a.x) > eps) return x < a.x;
        if (abs(y - a.y) > eps) return y < a.y;
        return z < a.z;
    }

    Point3D operator+(const Point3D &a) const {
        return Point3D(x + a.x, y + a.y, z + a.z);
    }

    Point3D operator-(const Point3D &a) const {
        return Point3D(x - a.x, y - a.y, z - a.z);
    }

    Point3D operator*(const T k) const {
        return Point3D(k * x, k * y, k * z);
    }

    Point3D operator/(const T k) const {
        return Point3D(x / k, y / k, z / k);
    }

    // 点积
    T operator*(const Point3D &a) const {
        return x * a.x + y * a.y + z * a.z;
    }

    // 叉积
    Point3D operator^(const Point3D &a) const {
        return Point3D(y * a.z - z * a.y, z * a.x - x * a.z, x * a.y - y * a.x);
    }

    T len2() const {
        return x * x + y * y + z * z;
    }

    // 浮点数专用
    long double len() const {
        return sqrtl((long double)(x * x + y * y + z * z));
    }
};

// 三维凸包的面
struct Face {
    int v[3];  // 三个顶点的下标，逆时针存储（从外部看）

    Face() {}
    Face(int a, int b, int c) {
        v[0] = a; v[1] = b; v[2] = c;
    }

    // 计算面的法向量（外法向量）
    Point3D normal(const vector<Point3D> &p) const {
        return (p[v[1]] - p[v[0]]) ^ (p[v[2]] - p[v[0]]);
    }

    // 判断点 q 是否在面的外侧
    // 返回值：> 0 在外侧，< 0 在内侧，= 0 在面上
    T point_outside(const vector<Point3D> &p, const Point3D &q) const {
        Point3D n = normal(p);
        return n * (q - p[v[0]]);
    }
};

// 三维凸包
struct ConvexHull3D {
    vector<Point3D> p;  // 所有点
    vector<Face> faces;  // 凸包的所有面

    ConvexHull3D(vector<Point3D> points) : p(points) {
        build();
    }

    void build() {
        int n = p.size();
        if (n < 4) {
            // 点数不足，无法构成三维凸包
            return;
        }

        // 随机打乱，提高期望性能
        random_shuffle(p.begin(), p.end());

        // 找到初始四面体
        // 先找三个不共线的点
        vector<int> init;
        init.push_back(0);

        // 找第二个点（与第一个点不同）
        for (int i = 1; i < n; i++) {
            if (!(p[i] == p[0])) {
                init.push_back(i);
                break;
            }
        }
        if (init.size() < 2) return;

        // 找第三个点（不与前两个点共线）
        for (int i = 0; i < n; i++) {
            Point3D v1 = p[init[1]] - p[init[0]];
            Point3D v2 = p[i] - p[init[0]];
            if ((v1 ^ v2).len2() > eps) {
                init.push_back(i);
                break;
            }
        }
        if (init.size() < 3) return;

        // 找第四个点（不与前三个点共面）
        for (int i = 0; i < n; i++) {
            Face f(init[0], init[1], init[2]);
            if (abs(f.point_outside(p, p[i])) > eps) {
                init.push_back(i);
                break;
            }
        }
        if (init.size() < 4) return;

        // 构造初始四面体
        // 确保第四个点在前三个点构成的面的外侧
        Face test(init[0], init[1], init[2]);
        if (test.point_outside(p, p[init[3]]) < 0) {
            swap(init[1], init[2]);
        }

        faces.push_back(Face(init[0], init[1], init[2]));
        faces.push_back(Face(init[0], init[3], init[1]));
        faces.push_back(Face(init[1], init[3], init[2]));
        faces.push_back(Face(init[2], init[3], init[0]));

        // 标记已使用的点
        vector<bool> used(n, false);
        for (int i : init) used[i] = true;

        // 增量添加剩余的点
        for (int i = 0; i < n; i++) {
            if (used[i]) continue;
            add_point(i);
        }
    }

    void add_point(int idx) {
        // 找到所有能"看到"点 idx 的面
        vector<bool> visible(faces.size(), false);
        for (int i = 0; i < faces.size(); i++) {
            if (faces[i].point_outside(p, p[idx]) > eps) {
                visible[i] = true;
            }
        }

        // 找到可见面的边界边
        map<pair<int, int>, int> edge_count;
        for (int i = 0; i < faces.size(); i++) {
            if (visible[i]) {
                for (int j = 0; j < 3; j++) {
                    int a = faces[i].v[j];
                    int b = faces[i].v[(j + 1) % 3];
                    if (a > b) swap(a, b);
                    edge_count[{a, b}]++;
                }
            }
        }

        // 边界边是只出现一次的边
        vector<pair<int, int>> boundary;
        for (auto &e : edge_count) {
            if (e.second == 1) {
                boundary.push_back(e.first);
            }
        }

        // 删除可见面
        vector<Face> new_faces;
        for (int i = 0; i < faces.size(); i++) {
            if (!visible[i]) {
                new_faces.push_back(faces[i]);
            }
        }

        // 用新点和边界边构造新的面
        for (auto &e : boundary) {
            int a = e.first, b = e.second;
            // 确定正确的顶点顺序
            // 需要找到包含边 (a,b) 的可见面，确定方向
            for (int i = 0; i < faces.size(); i++) {
                if (!visible[i]) continue;
                for (int j = 0; j < 3; j++) {
                    int v1 = faces[i].v[j];
                    int v2 = faces[i].v[(j + 1) % 3];
                    if ((v1 == a && v2 == b) || (v1 == b && v2 == a)) {
                        if (v1 == a && v2 == b) {
                            new_faces.push_back(Face(a, b, idx));
                        } else {
                            new_faces.push_back(Face(b, a, idx));
                        }
                        goto next_edge;
                    }
                }
            }
            next_edge:;
        }

        faces = new_faces;
    }

    // 获取凸包的所有顶点（去重）
    vector<int> get_vertices() const {
        set<int> vertex_set;
        for (const auto &f : faces) {
            for (int i = 0; i < 3; i++) {
                vertex_set.insert(f.v[i]);
            }
        }
        return vector<int>(vertex_set.begin(), vertex_set.end());
    }

    // 计算凸包的表面积（浮点数）
    long double surface_area() const {
        long double area = 0;
        for (const auto &f : faces) {
            Point3D n = f.normal(p);
            area += n.len() / 2.0;
        }
        return area;
    }

    // 计算凸包的体积（浮点数）
    long double volume() const {
        long double vol = 0;
        Point3D origin(0, 0, 0);
        for (const auto &f : faces) {
            // 四面体体积 = |a · (b × c)| / 6
            Point3D a = p[f.v[0]];
            Point3D b = p[f.v[1]];
            Point3D c = p[f.v[2]];
            vol += (long double)(a * (b ^ c)) / 6.0;
        }
        return abs(vol);
    }
};

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<Point3D> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y >> points[i].z;
        points[i].id = i;
    }

    ConvexHull3D hull(points);

    cout << "面数: " << hull.faces.size() << "\n";
    cout << "顶点数: " << hull.get_vertices().size() << "\n";
    cout << "表面积: " << fixed << setprecision(10) << hull.surface_area() << "\n";
    cout << "体积: " << fixed << setprecision(10) << hull.volume() << "\n";

    return 0;
}
