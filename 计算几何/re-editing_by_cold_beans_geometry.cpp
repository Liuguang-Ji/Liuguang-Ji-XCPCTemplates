// 初代模板作者：俊杰Charles
// 后续追加&debug：cold_beans

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
template <class T>
using ordered_set = tree<
    T,
    null_type,
    std::less<T>,
    rb_tree_tag,
    tree_order_statistics_node_update
>;
#define int long long

using T = long double;


const int eps=0;
// constexpr T eps=1e-8;
constexpr T INF=numeric_limits<T>::max();
constexpr T PI=3.1415926535897932384l;


struct Point
{
    T x,y;

    bool operator==(const Point &a) const {return (abs(x-a.x)<=eps && abs(y-a.y)<=eps);}
    bool operator<(const Point &a) const {if (abs(x-a.x)<=eps) return y<a.y-eps; return x<a.x-eps;}
    bool operator>(const Point &a) const {return !(*this<a || *this==a);}
    Point operator+(const Point &a) const {return {x+a.x,y+a.y};}
    Point operator-(const Point &a) const {return {x-a.x,y-a.y};}
    Point operator-() const {return {-x,-y};}
    Point operator*(const T k) const {return {k*x,k*y};}
    Point operator/(const T k) const {return {x/k,y/k};}
    T operator*(const Point &a) const {return x*a.x+y*a.y;}  // 点积
    T operator^(const Point &a) const {return x*a.y-y*a.x;}  // 叉积，注意优先级
    int toleft(const Point &a) const {const auto t=(*this)^a; return (t>eps)-(t<-eps);}  // to-left 测试
    T len2() const {return (*this)*(*this);}  // 向量长度的平方
    T dis2(const Point &a) const {return (a-(*this)).len2();}  // 两点距离的平方
    Point rot90() const {return {-y, x};}
    int quad() const // 象限判断 0:原点 1:x轴正 2:第一象限 3:y轴正 4:第二象限 5:x轴负 6:第三象限 7:y轴负 8:第四象限
    {
        if (abs(x)<=eps && abs(y)<=eps) return 0;
        if (abs(y)<=eps) return x>eps ? 1 : 5;
        if (abs(x)<=eps) return y>eps ? 3 : 7;
        return y>eps ? (x>eps ? 2 : 4) : (x>eps ? 8 : 6);
    }

    // 必须用浮点数
    T len() const {return sqrtl(len2());}  // 向量长度
    T dis(const Point &a) const {return sqrtl(dis2(a));}  // 两点距离
    T ang(const Point& a) const { return (len2()==0 || a.len2()==0) ? 0 : atan2l(fabsl(*this^a), *this*a ); } // 无符号夹角 [0, π]
    Point rot(const T rad) const {return {x*cos(rad)-y*sin(rad),x*sin(rad)+y*cos(rad)};}  // 逆时针旋转（给定角度）
    // Point rot(const T cosr,const T sinr) const {return {x*cosr-y*sinr,x*sinr+y*cosr};}  // 逆时针旋转（给定角度的正弦与余弦）

    //    // 有符号夹角 (-π, π]，左转为正
    //    T sang(const Point& a) const { return (len2()==0 || a.len2()==0) ? 0 : atan2l(*this^a, *this*a); }
};


// bool argcmp(const Point &a,const Point &b)
// {
//     return (a^b)>eps;
// }
// 半平面极角排序


struct Argcmp
{
    bool operator()(const Point &a,const Point &b) const
    {
        const int qa=a.quad(),qb=b.quad();
        if (qa!=qb) return qa<qb;
        const auto t=a^b;
        // if (abs(t)<=eps) return a*a<b*b-eps;  // 不同长度的向量需要分开
        return t>eps;
    }
    bool order(const Point &a, const Point &b) const { // 是否跨越360度
        if (!Argcmp()(a, b) && a.toleft(b) != 0) return true;
        return false;
    }
};
// 全平面极角排序


struct Line
{
    Point p,v;  // p 为直线上一点，v 为方向向量

    bool operator==(const Line &a) const {return v.toleft(a.v)==0 && v.toleft(p-a.p)==0;}
    int toleft(const Point &a) const {return v.toleft(a-p);}  // to-left 测试
    bool operator<(const Line &a) const  // 半平面交算法定义的排序
    {
        if (abs(v^a.v)<=eps && v*a.v>=-eps) return toleft(a.p)==-1;
        return Argcmp()(v,a.v);
    }

    // 必须用浮点数
    Point inter(const Line &a) const {return p+v*((a.v^(p-a.p))/(v^a.v));}  // 直线交点,先判定是否共线
    T dis(const Point &a) const {return abs(v^(a-p))/v.len();}  // 点到直线距离
    Point proj(const Point &a) const {return p+v*((v*(a-p))/(v*v));}  // 点在直线上的投影

    ll dis2(const Point &a) const {
        return abs(v ^ (a - p)) % mod * (abs(v ^ (a - p)) % mod) % mod *
               qmi(v.len2() % mod, mod - 2) % mod;
    }

    // ========== 新增：直线插值函数 ==========
    // 输入x坐标，返回直线上对应x的点（垂直直线返回空Point）
    Point interpolate_x(T x) const {
        // 方向向量v的x分量为0 → 垂直直线（x固定）
        if (fabs(v.x) <= eps) {
            // 如果输入x和直线x不一致，返回无效点；否则返回直线上任意点
            if (fabs(x - p.x) > eps) return Point{NAN, NAN};
            return p;  // 垂直直线返回基准点
        }

        // 直线参数方程：p + t*v → 求解t使得 p.x + t*v.x = x
        T t = (x - p.x) / v.x;
        return Point{p.x + t*v.x, p.y + t*v.y};
    }

    // 输入y坐标，返回直线上对应y的点（水平直线返回空Point）
    Point interpolate_y(T y) const {
        // 方向向量v的y分量为0 → 水平直线（y固定）
        if (fabs(v.y) <= eps) {
            // 如果输入y和直线y不一致，返回无效点；否则返回直线上任意点
            if (fabs(y - p.y) > eps) return Point{NAN, NAN};
            return p;  // 水平直线返回基准点
        }

        // 直线参数方程：p + t*v → 求解t使得 p.y + t*v.y = y
        T t = (y - p.y) / v.y;
        return Point{p.x + t*v.x, p.y + t*v.y};
    }

    // 判断两射线是否相交
    // -1: 非严格相交(端点或重叠) | 0: 不相交 | 1: 严格相交
    int is_ray_inter(const Line &a) const {
        const T d = v ^ a.v;
        const Point u = a.p - p;
        // 平行或重合情况
        if (abs(d) <= eps) {
            if (abs(u ^ v) > eps) return 0; // 平行不共线
            // 共线，判断是否有重叠部分
            if (v * a.v > eps) return -1; // 同向，必重叠
            if (u * v >= -eps) return -1; // 反向，判断是否面对面或相切
            return 0;
        }
        // 非平行情况，利用 Cramer 法则分子判断 t, u 正负
        // t = (u ^ a.v) / d, u = (u ^ v) / d
        const T num_t = u ^ a.v;
        const T num_u = u ^ v;

        // 判断 t >= 0 且 u >= 0
        // 即 num_t 与 d 同号(或0)，num_u 与 d 同号(或0)
        const int sgn_d = (d > eps) - (d < -eps);
        const int sgn_t = (num_t > eps) - (num_t < -eps);
        const int sgn_u = (num_u > eps) - (num_u < -eps);

        if (sgn_t * sgn_d >= 0 && sgn_u * sgn_d >= 0) {
            if (sgn_t == 0 || sgn_u == 0) return -1; // 交点在射线的端点
            return 1; // 严格相交
        }
        return 0;
    }
};

//线段
struct Segment
{
    Point a,b;

    bool operator<(const Segment &s) const {return make_pair(a,b)<make_pair(s.a,s.b);}

    // 判定性函数建议在整数域使用

    // 判断点是否在线段上
    // -1 点在线段端点 | 0 点不在线段上 | 1 点严格在线段上
    int is_on(const Point &p) const  
    {
        if (p==a || p==b) return -1;
        return (p-a).toleft(p-b)==0 && (p-a)*(p-b)<-eps;
    }

    // 判断线段直线是否相交
    // -1 直线经过线段端点 | 0 线段和直线不相交 | 1 线段和直线严格相交
    int is_inter(const Line &l) const
    {
        if (l.toleft(a)==0 || l.toleft(b)==0) return -1;
        return l.toleft(a)!=l.toleft(b);
    }
    
    // 判断两线段是否相交
    // -1 在某一线段端点处相交 | 0 两线段不相交 | 1 两线段严格相交
    int is_inter(const Segment &s) const
    {
        if (is_on(s.a) || is_on(s.b) || s.is_on(a) || s.is_on(b)) return -1;
        const Line l{a,b-a},ls{s.a,s.b-s.a};
        return l.toleft(s.a)*l.toleft(s.b)==-1 && ls.toleft(a)*ls.toleft(b)==-1;
    }

    // 点到线段距离（必须用浮点数）
    T dis(const Point &p) const
    {
        if ((p-a)*(b-a)<-eps || (p-b)*(a-b)<-eps) return min(p.dis(a),p.dis(b));
        const Line l{a,b-a};
        return l.dis(p);
    }

    // 两线段间距离（必须用浮点数）
    T dis(const Segment &s) const
    {
        if (is_inter(s)) return 0;
        return min({dis(s.a),dis(s.b),s.dis(a),s.dis(b)});
    }

    // ========== 新增：线段插值函数 ==========
    // 输入x坐标，返回线段上对应x的点（超出范围返回NAN）
    Point interpolate_x(T x) const {
        // 线段方向向量
        Point v = b - a;

        // 垂直线段（x固定）
        if (fabs(v.x) <= eps) {
            if (fabs(x - a.x) > eps) return Point{NAN, NAN};
            // 检查x是否在线段范围内（垂直线段x固定，只需确认输入x匹配）
            return Point{x, a.y};
        }

        // 计算参数t：t∈[0,1] 表示在线段上
        T t = (x - a.x) / v.x;
        // 超出线段范围返回无效点
        if (t < -eps || t > 1 + eps) return Point{NAN, NAN};

        // 限制t在[0,1]范围内（避免浮点误差）
        t = max(T(0), min(T(1), t));
        return Point{a.x + t*v.x, a.y + t*v.y};
    }

    // 输入y坐标，返回线段上对应y的点（超出范围返回NAN）
    Point interpolate_y(T y) const {
        // 线段方向向量
        Point v = b - a;

        // 水平线段（y固定）
        if (fabs(v.y) <= eps) {
            if (fabs(y - a.y) > eps) return Point{NAN, NAN};
            // 检查y是否在线段范围内（水平线段y固定，只需确认输入y匹配）
            return Point{a.x, y};
        }

        // 计算参数t：t∈[0,1] 表示在线段上
        T t = (y - a.y) / v.y;
        // 超出线段范围返回无效点
        if (t < -eps || t > 1 + eps) return Point{NAN, NAN};

        // 限制t在[0,1]范围内（避免浮点误差）
        t = max(T(0), min(T(1), t));
        return Point{a.x + t*v.x, a.y + t*v.y};
    }

    // 判断射线与线段是否相交 (Line l 视为射线)
    // -1: 非严格相交(端点或重叠) | 0: 不相交 | 1: 严格相交
    int is_ray_inter(const Line &l) const {
        const T c1 = l.v ^ (a - l.p);
        const T c2 = l.v ^ (b - l.p);

        // 1. 共线处理
        if (abs(c1) <= eps && abs(c2) <= eps) {
            // 射线起点在线段上 或 线段端点在射线前方
            if (is_on(l.p)) return -1;
            if (l.v * (a - l.p) >= -eps || l.v * (b - l.p) >= -eps) return -1;
            return 0;
        }

        // 2. 线段在直线同侧 (无法相交)
        // 注意：c1, c2 符号相同时乘积为正
        if ((c1 > eps && c2 > eps) || (c1 < -eps && c2 < -eps)) return 0;

        // 3. 计算射线参数 t 的分子分母
        // Intersect at P = l.p + t * l.v
        // t = ((a - l.p) ^ (b - a)) / (l.v ^ (b - a))
        // Denom = l.v ^ (b - a) = l.v ^ b - l.v ^ a = (l.v ^ (b - l.p)) - (l.v ^ (a - l.p)) = c2 - c1
        const T den = c2 - c1;
        const T num = (a - l.p) ^ (b - a);

        const int sgn_den = (den > eps) - (den < -eps);
        const int sgn_num = (num > eps) - (num < -eps);

        // 需要 t >= 0，即 num 与 den 同号 (或 num=0)
        if (sgn_num * sgn_den >= 0) {
            // t = 0，交点为射线起点
            if (sgn_num == 0) {
                // 如果射线起点在线段上(含端点)，则相交
                return is_on(l.p) ? -1 : 0;
            }
            // 检查是否交在线段端点
            if (abs(c1) <= eps || abs(c2) <= eps) return -1;
            return 1; // 严格相交
        }
        return 0; // t < 0，反向交点
    }
};


// 多边形
struct Polygon
{
    vector<Point> p;  // 以逆时针顺序存储

    size_t nxt(const size_t i) const {return i==p.size()-1?0:i+1;}
    size_t pre(const size_t i) const {return i==0?p.size()-1:i-1;}
    
    // 回转数
    // 返回值第一项表示点是否在多边形边上
    // 对于狭义多边形，回转数为 0 表示点在多边形外，否则点在多边形内
    pair<bool,int> winding(const Point &a) const
    {
        int cnt=0;
        for (size_t i=0;i<p.size();i++)
        {
            const Point u=p[i],v=p[nxt(i)];
            if (abs((a-u)^(a-v))<=eps && (a-u)*(a-v)<=eps) return {true,0};
            if (abs(u.y-v.y)<=eps) continue;
            const Line uv={u,v-u};
            if (u.y<v.y-eps && uv.toleft(a)<=0) continue;
            if (u.y>v.y+eps && uv.toleft(a)>=0) continue;
            if (u.y<a.y-eps && v.y>=a.y-eps) cnt++;
            if (u.y>=a.y-eps && v.y<a.y-eps) cnt--;
        }
        return {false,cnt};
    }

    // 多边形面积的两倍
    // 可用于判断点的存储顺序是顺时针或逆时针
    T area() const
    {
        T sum=0;
        for (size_t i=0;i<p.size();i++) sum+=p[i]^p[nxt(i)];
        return sum;
    }

    // 多边形的周长
    T circ() const
    {
        T sum=0;
        for (size_t i=0;i<p.size();i++) sum+=p[i].dis(p[nxt(i)]);
        return sum;
    }
};

//凸多边形
struct Convex: Polygon
{
    // 闵可夫斯基和
    Convex operator+(const Convex &c) const  
    {
        const auto &p=this->p;
        vector<Segment> e1(p.size()),e2(c.p.size()),edge(p.size()+c.p.size());
        vector<Point> res; res.reserve(p.size()+c.p.size());
        const auto cmp=[](const Segment &u,const Segment &v) {return Argcmp()(u.b-u.a,v.b-v.a);};
        for (size_t i=0;i<p.size();i++) e1[i]={p[i],p[this->nxt(i)]};
        for (size_t i=0;i<c.p.size();i++) e2[i]={c.p[i],c.p[c.nxt(i)]};
        rotate(e1.begin(),min_element(e1.begin(),e1.end(),cmp),e1.end());
        rotate(e2.begin(),min_element(e2.begin(),e2.end(),cmp),e2.end());
        merge(e1.begin(),e1.end(),e2.begin(),e2.end(),edge.begin(),cmp);
        const auto check=[](const vector<Point> &res,const Point &u)
        {
            const auto back1=res.back(),back2=*prev(res.end(),2);
            return (back1-back2).toleft(u-back1)==0 && (back1-back2)*(u-back1)>=-eps;
        };
        auto u=e1[0].a+e2[0].a;
        for (const auto &v:edge)
        {
            while (res.size()>1 && check(res,u)) res.pop_back();
            res.push_back(u);
            u=u+v.b-v.a;
        }
        if (res.size()>1 && check(res,res[0])) res.pop_back();
        return {res};
    }

    // 旋转卡壳
    // 例：凸多边形的直径的平方
    T rotcaliper() const
    {
        const auto &p=this->p;
        if (p.size()==1) return 0;
        if (p.size()==2) return p[0].dis2(p[1]);
        const auto area=[](const Point &u,const Point &v,const Point &w){return (w-u)^(w-v);};
        T ans=0;
        for (size_t i=0,j=1;i<p.size();i++)
        {
            const auto nxti=this->nxt(i);
            ans=max({ans,p[j].dis2(p[i]),p[j].dis2(p[nxti])});
            while (area(p[this->nxt(j)],p[i],p[nxti])>=area(p[j],p[i],p[nxti]))
            {
                j=this->nxt(j);
                ans=max({ans,p[j].dis2(p[i]),p[j].dis2(p[nxti])});
            }
        }
        return ans;
    }
    
    // 判断点是否在凸多边形内
    // 复杂度 O(logn)
    // -1 点在多边形边上 | 0 点在多边形外 | 1 点在多边形内
    int is_in(const Point &a) const
    {
        const auto &p=this->p;
        if (p.size()==1) return a==p[0]?-1:0;
        if (p.size()==2) return Segment{p[0],p[1]}.is_on(a)?-1:0; 
        if (a==p[0]) return -1;
        if ((p[1]-p[0]).toleft(a-p[0])==-1 || (p.back()-p[0]).toleft(a-p[0])==1) return 0;
        const auto cmp=[&](const Point &u,const Point &v){return (u-p[0]).toleft(v-p[0])==1;};
        const size_t i=lower_bound(p.begin()+1,p.end(),a,cmp)-p.begin();
        if (i==1) return Segment{p[0],p[i]}.is_on(a)?-1:0;
        if (i==p.size()-1 && Segment{p[0],p[i]}.is_on(a)) return -1;
        if (Segment{p[i-1],p[i]}.is_on(a)) return -1;
        return (p[i]-p[i-1]).toleft(a-p[i-1])>0;
    }

    // 凸多边形关于某一方向的极点
    // 复杂度 O(logn)
    // 参考资料：https://codeforces.com/blog/entry/48868
    template<typename F> size_t extreme(const F &dir) const
    {
        const auto &p=this->p;
        const auto check=[&](const size_t i){return dir(p[i]).toleft(p[this->nxt(i)]-p[i])>=0;};
        const auto dir0=dir(p[0]); const auto check0=check(0);
        if (!check0 && check(p.size()-1)) return 0;
        const auto cmp=[&](const Point &v)
        {
            const size_t vi=&v-p.data();
            if (vi==0) return 1;
            const auto checkv=check(vi);
            const auto t=dir0.toleft(v-p[0]);
            if (vi==1 && checkv==check0 && t==0) return 1;
            return checkv^(checkv==check0 && t<=0);
        };
        return partition_point(p.begin(),p.end(),cmp)-p.begin();
    }

    // 过凸多边形外一点求凸多边形的切线，返回切点下标
    // 复杂度 O(logn)
    // 必须保证点在多边形外
    pair<size_t,size_t> tangent(const Point &a) const
    {
        if (p.size() == 1) return {0, 0};
        if (p.size() == 2) return {0, 1};
        const size_t i=extreme([&](const Point &u){return u-a;});
        const size_t j=extreme([&](const Point &u){return a-u;});
        return {i,j};
    }

    // 求平行于给定直线的凸多边形的切线，返回切点下标
    // 复杂度 O(logn)
    pair<size_t,size_t> tangent(const Line &a) const
    {
        const size_t i=extreme([&](...){return a.v;});
        const size_t j=extreme([&](...){return -a.v;});
        return {i,j};
    }
    // second向量在first向量的左边

    // ---- 新增：用于弧段面积查询的前缀叉积 ----
    // sum[i] = Σ_{k=0..i} ( p[pre(k)] ^ p[k] )
    vector<T> sum;

    // 构建前缀叉积。注意：每次重建/更新凸多边形点序后都要调用一次
    void build_sum() {
        const auto &p = this->p;
        if (p.empty()) { sum.clear(); return; }
        vector<T> a(p.size());
        for (size_t i = 0; i < p.size(); ++i) {
            a[i] = p[this->pre(i)] ^ p[i];
        }
        sum.resize(p.size());
        partial_sum(a.begin(), a.end(), sum.begin());
    }

    // 查询整多边形的“有向面积*2”（与点序方向一致）
    // 若需要几何面积，取 abs(query_sum())。
    T query_sum() const {
        return sum.empty() ? 0 : sum.back();
    }

    // 查询从顶点 l 沿凸包存储顺序（逆时针）走到顶点 r 的有向“弧段面积*2”
    // 包含弧端点 (p[l], p[r]) 的那条三角形项 (p[r] ^ p[l])
    // 已自动处理绕回（l > r）的情况
    T query_sum(size_t l, size_t r) const {
        const auto &p = this->p;
        if (p.empty() || l == r) return 0;
        if (l <= r) return sum[r] - sum[l] + (p[r] ^ p[l]);
        return sum.back() - sum[l] + sum[r] + (p[r] ^ p[l]);
    }

    // 计算两个凸多边形的内切线，op为1靠逆时针，op为-1靠顺时针
    pair<Point, Point> tangent(const Convex &ra, int op) const
    {
        Point o = {0, 0};
        Point fir = o, sec = o;
        for (int k = 0; k < ra.p.size(); k++) {
            Point a = ra.p[k];
            const size_t i=extreme([&](const Point &u){return u-a;});
            const size_t j=extreme([&](const Point &u){return a-u;});
            Point way1 = p[i] - a, way2 = p[j] - a;
            Point prev = ra.p[ra.pre(k)] - a, next = ra.p[ra.nxt(k)] - a;

            if (way1.toleft(prev) * way1.toleft(next) >= 0) {
                if (sec == o || sec.toleft(way1) == op) {
                    sec = way1;
                    fir = a;
                }
            }
            if (way2.toleft(prev) * way2.toleft(next) >= 0) {
                if (sec == o || sec.toleft(way2) == op) {
                    sec = way2;
                    fir = a;
                }
            }
        }
        return {fir, sec + fir};
    }
};

// 圆
struct Circle
{
    Point c;
    T r; // 一般来说必须用浮点数

    bool operator==(const Circle &a) const {return c==a.c && abs(r-a.r)<=eps;}
    T circ() const {return 2*PI*r;}  // 周长
    T area() const {return PI*r*r;}  // 面积

    // 点与圆的关系
    // -1 圆上 | 0 圆外 | 1 圆内
    int is_in(const Point &p) const {const T d=p.dis(c); return abs(d-r)<=eps?-1:d<r-eps;}

    // 直线与圆关系
    // 0 相离 | 1 相切 | 2 相交
    int relation(const Line &l) const
    {
        const T d=l.dis(c);
        if (d>r+eps) return 0;
        if (abs(d-r)<=eps) return 1;
        return 2;
    }

    // 圆与圆关系
    // -1 相同 | 0 相离 | 1 外切 | 2 相交 | 3 内切 | 4 内含
    int relation(const Circle &a) const
    {
        if (*this==a) return -1;
        const T d=c.dis(a.c);
        if (d>r+a.r+eps) return 0;
        if (abs(d-r-a.r)<=eps) return 1;
        if (abs(d-abs(r-a.r))<=eps) return 3;
        if (d<abs(r-a.r)-eps) return 4;
        return 2;
    }

    // 直线与圆的交点
    vector<Point> inter(const Line &l) const
    {
        const T d=l.dis(c);
        const Point p=l.proj(c);
        const int t=relation(l);
        if (t==0) return vector<Point>();
        if (t==1) return vector<Point>{p};
        const T k=sqrt(r*r-d*d);
        return vector<Point>{p-(l.v/l.v.len())*k,p+(l.v/l.v.len())*k};
    }

    // 圆与圆交点
    vector<Point> inter(const Circle &a) const
    {
        const T d=c.dis(a.c);
        const int t=relation(a);
        if (t==-1 || t==0 || t==4) return vector<Point>();
        Point e=a.c-c; e=e/e.len()*r;
        if (t==1 || t==3) 
        {
            if (r*r+d*d-a.r*a.r>=-eps) return vector<Point>{c+e};
            return vector<Point>{c-e};
        }
        const T costh = (r*r+d*d-a.r*a.r)/(2*r*d), sinth = sqrt(1-costh*costh);
        return vector<Point>{c+e.rot(costh,-sinth),c+e.rot(costh,sinth)};
    }

    // 圆与圆交面积
    T inter_area(const Circle &a) const
    {
        const T d=c.dis(a.c);
        const int t=relation(a);
        if (t==-1) return area();
        if (t<2) return 0;
        if (t>2) return min(area(),a.area());
        const T costh1=(r*r+d*d-a.r*a.r)/(2*r*d),costh2=(a.r*a.r+d*d-r*r)/(2*a.r*d);
        const T sinth1=sqrt(1-costh1*costh1),sinth2=sqrt(1-costh2*costh2);
        const T th1=acos(costh1),th2=acos(costh2);
        return r*r*(th1-costh1*sinth1)+a.r*a.r*(th2-costh2*sinth2);
    }

    // 过圆外一点圆的切线
    vector<Line> tangent(const Point &a) const
    {
        const int t=is_in(a);
        if (t==1) return vector<Line>();
        if (t==-1)
        {
            const Point v={-(a-c).y,(a-c).x};
            return vector<Line>{{a,v}};
        }
        Point e=a-c; e=e/e.len()*r;
        const T costh=r/c.dis(a),sinth=sqrt(1-costh*costh);
        const Point t1=c+e.rot(costh,-sinth),t2=c+e.rot(costh,sinth);
        return vector<Line>{{a,t1-a},{a,t2-a}};
    }

    // 两圆的公切线
    vector<Line> tangent(const Circle &a) const
    {
        const int t=relation(a);
        vector<Line> lines;
        if (t==-1 || t==4) return lines;
        // t=1 (外切): 这条线是过切点的"内公切线"，垂直于圆心连线。
        //             它把两个圆隔开，不在凸包边界上。-> 必须去掉
        // t=3 (内切): 虽然是外围的线，但在圆凸包算法中，被包含的圆通常不贡献边界。
        //             且该点容易导致数值不稳定。-> 去掉通常无影响
        if (t==1 || t==3)
        {
            const Point p=inter(a)[0],v={-(a.c-c).y,(a.c-c).x};
            lines.push_back({p,v});
        }
        const T d=c.dis(a.c);
        const Point e=(a.c-c)/(a.c-c).len();
        if (t<=2) // 外公切线
        {
            const T costh=(r-a.r)/d,sinth=sqrt(1-costh*costh);
            const Point d1=e.rot(costh,-sinth),d2=e.rot(costh,sinth);
            const Point u1=c+d1*r,u2=c+d2*r,v1=a.c+d1*a.r,v2=a.c+d2*a.r;
            lines.push_back({u1,v1-u1}); lines.push_back({u2,v2-u2});
        }
        if (t==0) // 内公切线
        {
            const T costh=(r+a.r)/d,sinth=sqrt(1-costh*costh);
            const Point d1=e.rot(costh,-sinth),d2=e.rot(costh,sinth);
            const Point u1=c+d1*r,u2=c+d2*r,v1=a.c-d1*a.r,v2=a.c-d2*a.r;
            lines.push_back({u1,v1-u1}); lines.push_back({u2,v2-u2});
        }
        return lines;
    }

    // 圆的反演
    // auto result = circle.inverse(line);
    // if (std::holds_alternative<Circle>(result))
    // Circle c = std::get<Circle>(result);

    
    // variant<Circle, Line> inverse(const Line &l) const
    // {
    //     if (l.toleft(c)==0) return l;
    //     const Point v=l.toleft(c)==1?Point{l.v.y,-l.v.x}:Point{-l.v.y,l.v.x};
    //     const T d=r*r/l.dis(c);
    //     const Point p=c+v/v.len()*d;
    //     return Circle{(c+p)/2,d/2};
    // }
    
    // variant<Circle, Line> inverse(const Circle &a) const
    // {
    //     const Point v=a.c-c;
    //     if (a.is_in(c)==-1)
    //     {
    //         const T d=r*r/(a.r+a.r);
    //         const Point p=c+v/v.len()*d;
    //         return Line{p,{-v.y,v.x}};
    //     }
    //     if (c==a.c) return Circle{c,r*r/a.r};
    //     const T d1=r*r/(c.dis(a.c)-a.r),d2=r*r/(c.dis(a.c)+a.r);
    //     const Point p=c+v/v.len()*d1,q=c+v/v.len()*d2;
    //     return Circle{(p+q)/2,p.dis(q)/2};
    // }
};

// 圆与多边形面积交,注意加上abs
T area_inter(const Circle &circ,const Polygon &poly)
{
    const auto cal=[](const Circle &circ,const Point &a,const Point &b)
    {
        if ((a-circ.c).toleft(b-circ.c)==0) return 0.0l;
        const auto ina=circ.is_in(a),inb=circ.is_in(b);
        const Line ab={a,b-a};
        if (ina && inb) return ((a-circ.c)^(b-circ.c))/2;
        if (ina && !inb)
        {
            const auto t=circ.inter(ab);
            const Point p=t.size()==1?t[0]:t[1];
            const T ans=((a-circ.c)^(p-circ.c))/2;
            const T th=(p-circ.c).ang(b-circ.c);
            const T d=circ.r*circ.r*th/2;
            if ((a-circ.c).toleft(b-circ.c)==1) return ans+d;
            return ans-d;
        }
        if (!ina && inb)
        {
            const Point p=circ.inter(ab)[0];
            const T ans=((p-circ.c)^(b-circ.c))/2;
            const T th=(a-circ.c).ang(p-circ.c);
            const T d=circ.r*circ.r*th/2;
            if ((a-circ.c).toleft(b-circ.c)==1) return ans+d;
            return ans-d;
        }
        const auto p=circ.inter(ab);
        if (p.size()==2 && Segment{a,b}.dis(circ.c)<=circ.r+eps)
        {
            const T ans=((p[0]-circ.c)^(p[1]-circ.c))/2;
            const T th1=(a-circ.c).ang(p[0]-circ.c),th2=(b-circ.c).ang(p[1]-circ.c);
            const T d1=circ.r*circ.r*th1/2,d2=circ.r*circ.r*th2/2;
            if ((a-circ.c).toleft(b-circ.c)==1) return ans+d1+d2;
            return ans-d1-d2;
        }
        const T th=(a-circ.c).ang(b-circ.c);
        if ((a-circ.c).toleft(b-circ.c)==1) return circ.r*circ.r*th/2;
        return -circ.r*circ.r*th/2;
    };

    T ans=0;
    for (size_t i=0;i<poly.p.size();i++)
    {
        const Point a=poly.p[i],b=poly.p[poly.nxt(i)];
        ans+=cal(circ,a,b);
    }
    return ans;
}

// 点集的凸包
// Andrew 算法，复杂度 O(nlogn)
Convex convexhull(vector<Point> p)
{
    vector<Point> st;
    if (p.empty()) return Convex{st};
    if (p.size() == 1) return Convex{p};
    sort(p.begin(),p.end());
    const auto check=[](const vector<Point> &st,const Point &u)
    {
        const auto back1=st.back(),back2=*prev(st.end(),2);
        return (back1-back2).toleft(u-back1)<=0;
    };
    for (const Point &u:p)
    {
        while (st.size()>1 && check(st,u)) st.pop_back();
        st.push_back(u);
    }
    size_t k=st.size();
    p.pop_back(); reverse(p.begin(),p.end());
    for (const Point &u:p)
    {
        while (st.size()>k && check(st,u)) st.pop_back();
        st.push_back(u);
    }
    st.pop_back();
    return Convex{st};
}

// 半平面交
// 排序增量法，复杂度 O(nlogn)
// 输入与返回值都是用直线表示的半平面集合
vector<Line> halfinter(vector<Line> l, const T lim=1e18)
{
    const auto check=[](const Line &a,const Line &b,const Line &c){return a.toleft(b.inter(c))<0;};
    // 无精度误差的方法，但注意取值范围会扩大到三次方
    /*const auto check=[](const Line &a,const Line &b,const Line &c)
    {
        const Point p=a.v*(b.v^c.v),q=b.p*(b.v^c.v)+b.v*(c.v^(b.p-c.p))-a.p*(b.v^c.v);
        return p.toleft(q)<0;
    };*/
    l.push_back({{-lim,0},{0,-1}}); l.push_back({{0,-lim},{1,0}});
    l.push_back({{lim,0},{0,1}}); l.push_back({{0,lim},{-1,0}});
    sort(l.begin(),l.end());
    deque<Line> q;
    for (size_t i=0;i<l.size();i++)
    {
        if (i>0 && l[i-1].v.toleft(l[i].v)==0 && l[i-1].v*l[i].v>eps) continue;
        while (q.size()>1 && check(l[i],q.back(),q[q.size()-2])) q.pop_back();
        while (q.size()>1 && check(l[i],q[0],q[1])) q.pop_front();
        if (!q.empty() && q.back().v.toleft(l[i].v)<=0) return vector<Line>();
        q.push_back(l[i]);
    }
    while (q.size()>1 && check(q[0],q.back(),q[q.size()-2])) q.pop_back();
    while (q.size()>1 && check(q.back(),q[0],q[1])) q.pop_front();
    return vector<Line>(q.begin(),q.end());
}

// 点集形成的最小最大三角形
// 极角序扫描线，复杂度 O(n^2logn)
// 最大三角形问题可以使用凸包与旋转卡壳做到 O(n^2)
pair<T,T> minmax_triangle(const vector<Point> &vec)
{
    if (vec.size()<=2) return {0,0};
    vector<pair<int,int>> evt;
    evt.reserve(vec.size()*vec.size());
    T maxans=0,minans=INF;
    for (size_t i=0;i<vec.size();i++)
    {
        for (size_t j=0;j<vec.size();j++)
        {
            if (i==j) continue;
            if (vec[i]==vec[j]) minans=0;
            else evt.push_back({i,j});
        }
    }
    sort(evt.begin(),evt.end(),[&](const pair<int,int> &u,const pair<int,int> &v)
    {
        const Point du=vec[u.second]-vec[u.first],dv=vec[v.second]-vec[v.first];
        return Argcmp()({du.y,-du.x},{dv.y,-dv.x});
    });
    vector<size_t> vx(vec.size()),pos(vec.size());
    for (size_t i=0;i<vec.size();i++) vx[i]=i;
    sort(vx.begin(),vx.end(),[&](int x,int y){return vec[x]<vec[y];});
    for (size_t i=0;i<vx.size();i++) pos[vx[i]]=i;
    for (auto [u,v]:evt)
    {
        const size_t i=pos[u],j=pos[v];
        const size_t l=min(i,j),r=max(i,j);
        const Point vecu=vec[u],vecv=vec[v];
        if (l>0) minans=min(minans,abs((vec[vx[l-1]]-vecu)^(vec[vx[l-1]]-vecv)));
        if (r<vx.size()-1) minans=min(minans,abs((vec[vx[r+1]]-vecu)^(vec[vx[r+1]]-vecv)));
        maxans=max({maxans,abs((vec[vx[0]]-vecu)^(vec[vx[0]]-vecv)),abs((vec[vx.back()]-vecu)^(vec[vx.back()]-vecv))});
        if (i<j) swap(vx[i],vx[j]),pos[u]=j,pos[v]=i;
    }
    return {minans,maxans};
}

// 平面最近点对
// 扫描线，复杂度 O(nlogn)
T closest_pair(vector<Point> points)
{
    sort(points.begin(),points.end());
    const auto cmpy=[](const Point &a,const Point &b){if (abs(a.y-b.y)<=eps) return a.x<b.x-eps; return a.y<b.y-eps;};
    multiset<Point,decltype(cmpy)> s{cmpy};
    T ans=INF;
    for (size_t i=0,l=0;i<points.size();i++)
    {
        const T sqans=sqrtl(ans)+1;
        while (l<i && points[i].x-points[l].x>=sqans) s.erase(s.find(points[l++]));
        for (auto it=s.lower_bound(Point{-INF,points[i].y-sqans});it!=s.end()&&it->y-points[i].y<=sqans;it++)
        {
            ans=min(ans,points[i].dis2(*it));
        }
        s.insert(points[i]);
    }
    return ans;
}

// 判断多条线段是否有交点
// 扫描线，复杂度 O(nlogn)
bool segs_inter(const vector<Segment> &segs)
{
    if (segs.empty()) return false;
    using seq_t=tuple<T,int,Segment>;  // x坐标 出入点 线段
    const auto seqcmp=[](const seq_t &u, const seq_t &v)
    {
        const auto [u0,u1,u2]=u;
        const auto [v0,v1,v2]=v;
        if (abs(u0-v0)<=eps) return make_pair(u1,u2)<make_pair(v1,v2);
        return u0<v0-eps;
    };
    vector<seq_t> seq;
    for (auto seg:segs)
    {
        if (seg.a.x>seg.b.x+eps) swap(seg.a,seg.b);
        seq.push_back({seg.a.x,0,seg});
        seq.push_back({seg.b.x,1,seg});
    }
    sort(seq.begin(),seq.end(),seqcmp);
    T x_now;
    auto cmp=[&](const Segment &u, const Segment &v)
    {
        if (abs(u.a.x-u.b.x)<=eps || abs(v.a.x-v.b.x)<=eps) return u.a.y<v.a.y-eps;
        return ((x_now-u.a.x)*(u.b.y-u.a.y)+u.a.y*(u.b.x-u.a.x))*(v.b.x-v.a.x)<((x_now-v.a.x)*(v.b.y-v.a.y)+v.a.y*(v.b.x-v.a.x))*(u.b.x-u.a.x)-eps;
    };
    multiset<Segment,decltype(cmp)> s{cmp};
    for (const auto [x,o,seg]:seq)
    {
        x_now=x;
        const auto it=s.lower_bound(seg);
        if (o==0)
        {
            if (it!=s.end() && seg.is_inter(*it)) return true;
            if (it!=s.begin() && seg.is_inter(*prev(it))) return true;
            s.insert(seg);
        }
        else
        {
            if (next(it)!=s.end() && it!=s.begin() && (*prev(it)).is_inter(*next(it))) return true;
            s.erase(it);
        }
    }
    return false;
}

// 多边形面积并
// 轮廓积分，复杂度 O(n^2logn)，n为边数
// ans[i] 表示被至少覆盖了 i+1 次的区域的面积
vector<T> area_union(const vector<Polygon> &polys)
{
    const size_t siz=polys.size();
    vector<vector<pair<Point,Point>>> segs(siz);
    const auto check=[](const Point &u,const Segment &e){return !((u<e.a && u<e.b) || (u>e.a && u>e.b));};

    auto cut_edge=[&](const Segment &e,const size_t i)
    {
        const Line le{e.a,e.b-e.a};
        vector<pair<Point,int>> evt;
        evt.push_back({e.a,0}); evt.push_back({e.b,0});
        for (size_t j=0;j<polys.size();j++)
        {
            if (i==j) continue;
            const auto &pj=polys[j];
            for (size_t k=0;k<pj.p.size();k++)
            {
                const Segment s={pj.p[k],pj.p[pj.nxt(k)]};
                if (le.toleft(s.a)==0 && le.toleft(s.b)==0)
                {
                    evt.push_back({s.a,0});
                    evt.push_back({s.b,0});
                }
                else if (s.is_inter(le))
                {
                    const Line ls{s.a,s.b-s.a};
                    const Point u=le.inter(ls);
                    if (le.toleft(s.a)<0 && le.toleft(s.b)>=0) evt.push_back({u,-1});
                    else if (le.toleft(s.a)>=0 && le.toleft(s.b)<0) evt.push_back({u,1});
                }
            }
        }
        sort(evt.begin(),evt.end());
        if (e.a>e.b) reverse(evt.begin(),evt.end());
        int sum=0;
        for (size_t i=0;i<evt.size();i++)
        {
            sum+=evt[i].second;
            const Point u=evt[i].first,v=evt[i+1].first;
            if (!(u==v) && check(u,e) && check(v,e)) segs[sum].push_back({u,v});
            if (v==e.b) break;
        }
    };
    
    for (size_t i=0;i<polys.size();i++)
    {
        const auto &pi=polys[i];
        for (size_t k=0;k<pi.p.size();k++)
        {
            const Segment ei={pi.p[k],pi.p[pi.nxt(k)]};
            cut_edge(ei,i);
        }
    }
    vector<T> ans(siz);
    for (size_t i=0;i<siz;i++)
    {
        T sum=0;
        sort(segs[i].begin(),segs[i].end());
        int cnt=0;
        for (size_t j=0;j<segs[i].size();j++)
        {
            if (j>0 && segs[i][j]==segs[i][j-1]) segs[i+(++cnt)].push_back(segs[i][j]);
            else cnt=0,sum+=segs[i][j].first^segs[i][j].second;
        }
        ans[i]=sum/2;
    }
    return ans;
}

// 圆面积并
// 轮廓积分，复杂度 O(n^2logn)
// ans[i] 表示被至少覆盖了 i+1 次的区域的面积
vector<T> area_union(const vector<Circle> &circs)
{
    const size_t siz=circs.size();
    using arc_t=tuple<Point,T,T,T>;
    vector<vector<arc_t>> arcs(siz);
    const auto eq=[](const arc_t &u,const arc_t &v)
    {
        const auto [u1,u2,u3,u4]=u;
        const auto [v1,v2,v3,v4]=v;
        return u1==v1 && abs(u2-v2)<=eps && abs(u3-v3)<=eps && abs(u4-v4)<=eps;
    };

    auto cut_circ=[&](const Circle &ci,const size_t i)
    {
        vector<pair<T,int>> evt;
        evt.push_back({-PI,0}); evt.push_back({PI,0});
        int init=0;
        for (size_t j=0;j<circs.size();j++)
        {
            if (i==j) continue;
            const Circle &cj=circs[j];
            if (ci.r<cj.r-eps && ci.relation(cj)>=3) init++;
            const auto inters=ci.inter(cj);
            if (inters.size()==1) evt.push_back({atan2l((inters[0]-ci.c).y,(inters[0]-ci.c).x),0});
            if (inters.size()==2)
            {
                const Point dl=inters[0]-ci.c,dr=inters[1]-ci.c;
                T argl=atan2l(dl.y,dl.x),argr=atan2l(dr.y,dr.x);
                if (abs(argl+PI)<=eps) argl=PI;
                if (abs(argr+PI)<=eps) argr=PI;
                if (argl>argr+eps)
                {
                    evt.push_back({argl,1}); evt.push_back({PI,-1});
                    evt.push_back({-PI,1}); evt.push_back({argr,-1});
                }
                else
                {
                    evt.push_back({argl,1});
                    evt.push_back({argr,-1});
                }
            }
        }
        sort(evt.begin(),evt.end());
        int sum=init;
        for (size_t i=0;i<evt.size();i++)
        {
            sum+=evt[i].second;
            if (abs(evt[i].first-evt[i+1].first)>eps) arcs[sum].push_back({ci.c,ci.r,evt[i].first,evt[i+1].first});
            if (abs(evt[i+1].first-PI)<=eps) break;
        }
    };

    const auto oint=[](const arc_t &arc)
    {
        const auto [cc,cr,l,r]=arc;
        if (abs(r-l-PI-PI)<=eps) return 2.0l*PI*cr*cr;
        return cr*cr*(r-l)+cc.x*cr*(sin(r)-sin(l))-cc.y*cr*(cos(r)-cos(l));
    };

    for (size_t i=0;i<circs.size();i++)
    {
        const auto &ci=circs[i];
        cut_circ(ci,i);
    }
    vector<T> ans(siz);
    for (size_t i=0;i<siz;i++)
    {
        T sum=0;
        sort(arcs[i].begin(),arcs[i].end());
        int cnt=0;
        for (size_t j=0;j<arcs[i].size();j++)
        {
            if (j>0 && eq(arcs[i][j],arcs[i][j-1])) arcs[i+(++cnt)].push_back(arcs[i][j]);
            else cnt=0,sum+=oint(arcs[i][j]);
        }
        ans[i]=sum/2;
    }
    return ans;
}

// —— 动态凸包（仅插入）——
// 依赖：Point（含 + - ^ * dis 等）、eps
struct DynConvex {
    struct Chain {
        // s：按 x, y 递增（使用 Point::operator<）
        ordered_set<Point> s;
        long double sum_len = 0;   // 该链所有相邻边长之和
        long double sum_cross = 0; // 该链所有相邻边(a->b)的叉积和
        int sign;                  // +1: 下链(需保持左转)；-1: 上链(需保持右转)

        Chain(int _sign = +1) : sign(_sign) {}

        using It = ordered_set<Point>::iterator;

        static inline long double L(T v) { return (long double)v; }
        static inline long double distLL(const Point &a, const Point &b) {
            long double dx = L(a.x) - L(b.x);
            long double dy = L(a.y) - L(b.y);
            return sqrtl(dx*dx + dy*dy);
        }

        inline void add_edge(const Point &a, const Point &b) {
            if (abs(a.x - b.x) <= eps && abs(a.y - b.y) <= eps) return;
            sum_cross += (long double)(a ^ b);
            sum_len   += distLL(a, b);
        }
        inline void del_edge(const Point &a, const Point &b) {
            if (abs(a.x - b.x) <= eps && abs(a.y - b.y) <= eps) return;
            sum_cross -= (long double)(a ^ b);
            sum_len   -= distLL(a, b);
        }

        // 在当前集合连接新点 it：删(L,R)，加(L,it),(it,R)
        inline void link_new_vertex(It it) {
            It Lft = (it == s.begin() ? s.end() : std::prev(it));
            It Rgt = std::next(it);
            if (Lft != s.end() && Rgt != s.end()) del_edge(*Lft, *Rgt);
            if (Lft != s.end()) add_edge(*Lft, *it);
            if (Rgt != s.end()) add_edge(*it, *Rgt);
        }

        // 删除 it：删(L,it),(it,R)，加(L,R)
        inline void unlink_and_erase(It it) {
            It Lft = (it == s.begin() ? s.end() : std::prev(it));
            It Rgt = std::next(it);
            if (Lft != s.end()) del_edge(*Lft, *it);
            if (Rgt != s.end()) del_edge(*it, *Rgt);
            if (Lft != s.end() && Rgt != s.end()) add_edge(*Lft, *Rgt);
            s.erase(it);
        }

        // 以 b 为中点，判断 a->b->c 是否违背链的凸性
        inline bool bad(It b) const {
            if (b == s.begin()) return false;
            It a = std::prev(b);
            It c = std::next(b);
            if (c == s.end()) return false;
            long double turn = (long double)((*b - *a) ^ (*c - *b));
            // 下链需保持左转(>0)；上链需保持右转(<0)
            return (sign * turn) <= 0; // collinear 去掉中点
        }

        // 处理“同 x 只保留极值 y”：下链保留较小 y，上链保留较大 y
        // 返回：若 it 被抛弃则返回 false；若保留 it 同时可能删掉邻居则返回 true
        inline bool resolve_same_x(It &it) {
            // 与左邻同 x
            if (it != s.begin()) {
                It Lft = std::prev(it);
                if (abs(it->x - Lft->x) <= eps) {
                    if (sign == +1) { // 下链：保留更小的 y
                        if (it->y <= Lft->y - eps) { unlink_and_erase(Lft); }
                        else { unlink_and_erase(it); return false; }
                    } else {          // 上链：保留更大的 y
                        if (it->y >= Lft->y + eps) { unlink_and_erase(Lft); }
                        else { unlink_and_erase(it); return false; }
                    }
                }
            }
            // 与右邻同 x
            It Rgt = std::next(it);
            if (Rgt != s.end() && abs(it->x - Rgt->x) <= eps) {
                if (sign == +1) {
                    if (it->y <= Rgt->y - eps) { unlink_and_erase(Rgt); }
                    else { unlink_and_erase(it); return false; }
                } else {
                    if (it->y >= Rgt->y + eps) { unlink_and_erase(Rgt); }
                    else { unlink_and_erase(it); return false; }
                }
            }
            return true;
        }

        // 插入点 p 到该链；返回 true 表示该点参与了该链（成为或保留为边界点）
        bool insert_point(const Point &p) {
            auto [it, ok] = s.insert(p);
            if (!ok) return false;       // 完全相同的点（根据你的 Point== 定义）直接无变化
            link_new_vertex(it);         // 先把 it 接入边集（维护 sum_*）

            if (!resolve_same_x(it)) return false; // 被同 x 的更优点挤掉

            // 左侧清理（删掉使得 a-b-it 不满足凸性的 b）
            while (it != s.begin()) {
                It b = std::prev(it);
                if (b == s.begin()) break;
                if (!bad(b)) break;
                unlink_and_erase(b);
            }
            // 右侧清理（删掉使得 it-b-c 不满足凸性的 b）
            while (true) {
                It b = std::next(it);
                if (b == s.end()) break;
                It c = std::next(b);
                if (c == s.end()) break;
                if (!bad(b)) break;
                unlink_and_erase(b);
            }
            // 若 it 自身位于链内部（被夹掉），移除之
            if (bad(it)) { unlink_and_erase(it); return false; }
            return true;
        }

        // 判定点 p 相对于链的位置
        // 返回: 1 (内侧/有效侧), -1 (在链上), 0 (外侧/无效侧)
        int judge(const Point &p) const {
            if (s.empty()) return 0;
            // 1. X 轴范围检查
            if (p.x < s.begin()->x - eps || p.x > s.rbegin()->x + eps) return 0;

            // 2. 二分查找右侧临界点 R (first point with x >= p.x)
            // 注意：构造一个 y 极小的点来确保找到正确的 x
            auto it = s.lower_bound({p.x, -4e18});

            // Case A: 与顶点 x 坐标重合 (或非常接近)
            if (it != s.end() && abs(it->x - p.x) <= eps) {
                long double dy = p.y - it->y;
                if (abs(dy) <= eps) return -1;
                // 下链(+1)需 y >= it->y; 上链(-1)需 y <= it->y
                return (sign * dy > 0) ? 1 : 0;
            }

            // Case B: 落在两点之间 (L -> R)
            if (it == s.begin()) return 0; // 理论上被范围检查拦截，防个万一
            auto L = std::prev(it);

            // 计算叉积 (L->R) ^ (L->p)
            long double cp = (long double)((*it - *L) ^ (p - *L));
            if (abs(cp) <= eps) return -1;

            // 下链(+1)需左转(cp>0); 上链(-1)需右转(cp<0) -> 统一为 sign * cp > 0
            return (sign * cp > 0) ? 1 : 0;
        }
    };

    Chain lower{+1}, upper{-1};

    // 对外接口：插入点；返回是否改变了凸包（进入了上链或下链至少一条）
    bool insert(const Point &p) {
        bool a = lower.insert_point(p);
        bool b = upper.insert_point(p);
        return a || b;
    }

    // —— O(1) 查询 ——
    // 有向面积的两倍（与点序方向一致，下链 - 上链）
    long double area2() const {
        return lower.sum_cross - upper.sum_cross;
    }
    // 几何面积（非负）
    long double area() const {
        long double a2 = area2();
        return fabsl(a2) * 0.5L;
    }
    // 周长
    long double circ() const {
        return lower.sum_len + upper.sum_len;
    }

    T check(T va) {
        // 在“下链 lower”上，求 min (y - r * x)
        const auto &S = lower.s;
        int n = (int)S.size();
        if (n == 0) assert(false);

        auto val = [&](int idx) -> T {
            const Point &p = *S.find_by_order(idx);
            return p.y - p.x * va;
        };

        int L = 0, R = n - 1;
        while (R - L > 3) {
            int m1 = L + (R - L) / 3;
            int m2 = R - (R - L) / 3;
            if (val(m1) <= val(m2)) {
                R = m2 - 1;
            } else {
                L = m1 + 1;
            }
        }
        T best = val(L);
        for (int i = L + 1; i <= R; i++) {
            best = min(best, val(i));
        }
        return best;
    }

    // 判断点是否在凸包内
    // 返回: 1 (内部), -1 (边界), 0 (外部)
    int is_in(const Point &p) const {
        int l = lower.judge(p);
        int u = upper.judge(p);

        // 只要有一侧在外侧，就在凸包外
        if (l == 0 || u == 0) return 0;

        // 如果有一侧在边界上，且另一侧在内侧(或边界)，则为边界
        if (l == -1 || u == -1) return -1;

        // 两侧都在内侧
        return 1;
    }
};

// A = Vy
// B = −Vx
// C = Vx * y0 − Vy * x0 (点向转一般)
// ax + by + c = 0  ->  Line { p, v }
// 保证 v^(X - p) == a*x + b*y + c


// 单位化，一个很常用的小工具
Point norm(const Point &p) {
    T L = p.len();
    if (L <= eps) return {0, 0};   // 零向量自己处理
    return p / L;
}

// 已知同起点向量 u, v，返回它们夹角（小于等于 π）的角平分线方向（单位向量）
Point angle_bisector(const Point &u, const Point &v) {
    Point nu = norm(u);
    Point nv = norm(v);
    if (nu.len() <= eps) return nv;   // u 太短，就退化成 v 的方向
    if (nv.len() <= eps) return nu;   // v 太短，就退化成 u 的方向

    Point bis = nu + nv;              // 角平分线方向（未归一化）

    // 如果两向量近似反向，nu + nv ≈ 0，这时“内角”≈π，常规角平分线退化
    if (bis.len() <= eps) {
        // 这里给一条与 u 垂直的单位向量，按需也可以直接返回 {0,0}
        bis = Point{-nu.y, nu.x};
    }
    return norm(bis);
}

// 辅助函数：扩展欧几里得算法
// 求解 a*x + b*y = gcd(a, b)，返回值为 gcd(a, b)
T exgcd(T a, T b, T &x, T &y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    T d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}

// ax + by + c = 0 -> Line { p, v }
// 保证 p 和 v 都是整数
// 前提：输入数据保证直线必定经过整数点（即 c 能被 gcd(a,b) 整除）
inline Line from_axbyc(T a, T b, T c) {
    Point v = { b, -a };
    T x0, y0;
    T g = exgcd(a, b, x0, y0); // 此时 x0, y0 满足 a*x0 + b*y0 = g
    T k = -c / g;
    Point p = { x0 * k, y0 * k };

    return { p, v };
}

using Seg = pair<T, T>;
const T INF = PI; // 根据题目要求修改全集范围

//判断两个区间 $[L_1, R_1]$ 和 $[L_2, R_2]$ 是否有交：$$\max(L_1, L_2) <= \min(R_1, R_2)$$
// 1. 线段并 (O(NlogN))
vector<Seg> get_union(vector<Seg> s) {
    if (s.empty()) return {};
    sort(s.begin(), s.end());
    vector<Seg> res = {s[0]};
    for (auto& p : s) {
        if (p.first <= res.back().second)
            res.back().second = max(res.back().second, p.second);
        else
            res.push_back(p);
    }
    return res;
}

// 2. 线段交 (O(N))
vector<Seg> get_inter(const vector<Seg>& s) {
    if (s.empty()) return {};
    T L = -INF, R = INF;
    for (auto& p : s) {
        L = max(L, p.first);
        R = min(R, p.second);
    }
    return L < R ? vector<Seg>{{L, R}} : vector<Seg>{};
}

// 辅助：区间取反 (求一组有序不相交区间的补集)
vector<Seg> get_comp_base(const vector<Seg>& s, T min_v = -PI, T max_v = PI) {
    vector<Seg> res;
    T cur = min_v;
    for (auto& p : s) {
        if (cur < p.first) res.push_back({cur, p.first});
        cur = max(cur, p.second);
    }
    if (cur < max_v) res.push_back({cur, max_v});
    return res;
}

// 3. 线段并的补集
vector<Seg> get_union_comp(const vector<Seg>& s, double min_v = -PI, double max_v = PI) {
    return get_comp_base(get_union(s), min_v, max_v);
}

// 4. 线段交的补集
vector<Seg> get_inter_comp(const vector<Seg>& s, double min_v = -PI, double max_v = PI) {
    return get_comp_base(get_inter(s), min_v, max_v);
}

// 判断两组区间是否有交集 (用于检测对径点)
bool check_overlap(vector<Seg>& A, vector<Seg>& B) {
    // 混合 A 和 B，检查是否有任何来自 A 的区间和来自 B 的区间重叠
    // 更简单的方法：全部放到一起排序，看有没有重叠。
    // 但因为我们只关心 A 和 B 的重叠，不关心 A内部或 B内部，
    // 不过因为 A 和 B 内部已经是 disjoint 的，所以只要有重叠，一定是 A 和 B 之间。
    vector<Seg> all = A;
    all.insert(all.end(), B.begin(), B.end());
    sort(all.begin(), all.end());

    for (size_t i = 0; i + 1 < all.size(); ++i) {
        // 如果前一个的右端点 > 后一个的左端点，说明有重叠
        if (all[i].second > all[i+1].first + eps) return true;
    }
    return false;
}

// ==========================================
// 函数：get_blocked_arc
// 功能：计算主圆被小圆覆盖的圆弧角度范围
// 输入：
//   R_main: 主圆半径 (圆心默认为 0,0)
//   x, y, r_sub: 覆盖圆(小圆)的参数
// 返回：
//   vector<Seg>: 被覆盖的角度区间列表。
//   通常返回 0个(无交点), 1个(正常), 或 2个(跨越 PI/-PI 边界) 区间。
//   区间范围保证在 (-PI, PI] 之间。
// ==========================================
vector<Seg> get_blocked_arc(T R_main, T x, T y, T r_sub) {
    T d2 = x * x + y * y;
    T d = sqrt(d2);

    // 情况 1: 相离或外切 (无重叠部分影响主圆边界)
    // d >= R + r
    if (d >= R_main + r_sub - eps) return {};

    // 情况 2: 内含 (小圆在主圆内部，未触及主圆边界)
    // d + r <= R  => d <= R - r
    if (d <= R_main - r_sub + eps) return {};

    // 情况 3: 包含 (小圆完全吞噬了主圆，实际上题目保证不存在此情况，但为了鲁棒性)
    // r >= R + d
    if (r_sub >= R_main + d - eps) return {{-PI, PI}}; // 全覆盖

    // 情况 4: 相交，使用余弦定理计算张角
    // r_sub^2 = R^2 + d^2 - 2*R*d*cos(delta)
    T cos_delta = (R_main * R_main + d2 - r_sub * r_sub) / (2.0 * R_main * d);

    // 钳制数值防止 NaN
    if (cos_delta > 1.0) cos_delta = 1.0;
    if (cos_delta < -1.0) cos_delta = -1.0;

    T delta = acos(cos_delta);      // 半张角
    T mid_ang = atan2(y, x);        // 中心角

    T L = mid_ang - delta;
    T R = mid_ang + delta;

    // 辅助 lambda: 角度归一化到 (-PI, PI]
    auto normalize = [&](T a) {
        while (a <= -PI) a += 2 * PI;
        while (a > PI) a -= 2 * PI;
        return a;
    };

    T L_norm = normalize(L);
    T R_norm = normalize(R);

    // 判断区间连通性
    // 因为是劣弧（或逻辑上的连续段），如果 L <= R 说明没跨越切断线
    // 如果 L > R 说明跨越了 PI/-PI 边界
    if (L_norm <= R_norm) {
        return {{L_norm, R_norm}};
    } else {
        return {{L_norm, PI}, {-PI, R_norm}};
    }
}

// 传入三个点，返回外接圆
Circle get_circumcircle(Point p1, Point p2, Point p3) {
    T a1 = 2 * (p2.x - p1.x);
    T b1 = 2 * (p2.y - p1.y);
    T c1 = p2.x * p2.x + p2.y * p2.y - p1.x * p1.x - p1.y * p1.y;
    T a2 = 2 * (p3.x - p2.x);
    T b2 = 2 * (p3.y - p2.y);
    T c2 = p3.x * p3.x + p3.y * p3.y - p2.x * p2.x - p2.y * p2.y;
    T det = a1 * b2 - a2 * b1;
    if (abs(det) <= eps) {
        // 三点共线，理论上不应进入此分支，除非数据有误或逻辑需要退化处理
        // 在SEC算法中，这里可以 assert(0) 或者返回两点直径圆
        return { {0,0}, INF };
    }
    Point center;
    center.x = (c1 * b2 - c2 * b1) / det;
    center.y = (a1 * c2 - a2 * c1) / det;
    return { center, center.dis(p1) };
}

Circle min_cover_circle(vector<Point> ps) {
    int n = ps.size();
    random_shuffle(ps.begin(), ps.end());
    Circle cir; cir.c = ps[0]; cir.r = 0;
    for (int i = 0; i < n; i++) {
        if (cir.is_in(ps[i])) continue;
        cir.c = ps[i]; cir.r = 0;
        for (int j = 0; j < i; j++) {
            if (cir.is_in(ps[j])) continue;
            cir.c = (ps[i] + ps[j]) / 2;
            cir.r = ps[i].dis(ps[j]) / 2;
            for (int k = 0; k < j; k++) {
                if (cir.is_in(ps[k])) continue;
                cir = get_circumcircle(ps[i], ps[j], ps[k]);
            }
        }
    }
    return cir;
}

// ==========================================
// 函数：get_apollonius_circle
// 功能：构建阿波罗尼斯圆
// 定义：集合 P 满足 dist(P, B) <= k * dist(P, A) 的边界圆
// 参数：
//   A: 参考点 (分母对应的点)
//   B: 参考点 (分子对应的点，即距离较近的一侧，若 k < 1)
//   k: 比率 (必须 k != 1, 且 k > 0)
// 返回：
//   Circle 结构体
// 注意：
//   如果 k < 1，圆包裹点 B。
//   如果 k > 1，圆包裹点 A。
//   如果 k = 1，这是垂直平分线，返回半径为 -1 的非法圆。
// ==========================================
Circle get_apollonius_circle(Point A, Point B, T k) {
    // 处理特殊情况 k=1 (垂直平分线，不是圆)
    if (abs(k - 1.0) <= eps) {
        return {{0, 0}, -1}; // 返回非法圆
    }
    T k2 = k * k;
    // 1. 计算圆心 O = (B - k^2 * A) / (1 - k^2)
    // 注意运算优先级和你的 Point 运算符重载
    Point O = (B - A * k2) / (1.0 - k2);
    // 2. 计算半径 R = k * dist(A, B) / |1 - k^2|
    T dist_AB = (A - B).len();
    T R = (k * dist_AB) / fabsl(1.0 - k2);
    return {O, R};
}

// 计算圆集合凸包的周长 面积
// 注意需要稍微修改两圆相切函数
long double circle_convex_hull_perimeter(const vector<Circle>& circs) {
    int n = circs.size();
    if (n == 0) return 0;
    if (n == 1) return circs[0].circ();

    vector<Point> points;
    long double max_r = 0;

    // 1. 收集所有可能的切点
    for (int i = 0; i < n; i++) {
        max_r = max(max_r, circs[i].r);
        for (int j = 0; j < i; j++) {
            // 获取两圆公切线
            // 注意：圆凸包只需要外公切线，但这份AC代码处理了所有切线
            // 实际上只有外公切线的切点才可能在凸包上，内公切线切点必在内部
            // 不过 check 函数会把内公切点过滤掉，所以无所谓
            auto lines = circs[i].tangent(circs[j]);
            for (const auto& l : lines) {
                // l.p 是圆i上的切点， l.p + l.v 是圆j上的切点
                Point u = l.p;
                Point v = l.p + l.v;

                // 标记所属圆ID
                u.id = i;
                v.id = j;

                // 2. 过滤无效点：点不能在任何圆内部
                auto is_valid = [&](const Point& p, int id) {
                    for (int k = 0; k < n; k++) {
                        if (k == id) continue;
                        // 判定点 p 是否在圆 k 内 (严格内部返回1)
                        if (circs[k].is_in(p) == 1) return false;
                    }
                    return true;
                };

                if (is_valid(u, i)) points.push_back(u);
                if (is_valid(v, j)) points.push_back(v);
            }
        }
    }

    // 特判：同心圆或包含关系导致无有效切点
    if (points.empty()) return 2 * PI * max_r;

    // 3. 对切点求凸包
    Convex hull = convexhull(points); // 使用你的 Andrew 算法模板

    // 4. 累加周长
    long double perimeter = 0;
    size_t sz = hull.p.size();
    for (size_t i = 0; i < sz; i++) {
        Point u = hull.p[i];
        Point v = hull.p[hull.nxt(i)];

        // if (u.dis(v) < eps) continue;

        if (u.id == v.id) {
            // 同一圆上的弧
            long double r = circs[u.id].r;
            // 计算圆心角
            // 使用 (u-c).ang(v-c) 计算无符号夹角 [0, PI]
            long double angle = (u - circs[u.id].c).ang(v - circs[u.id].c);

            perimeter += r * angle;
        } else {
            // 不同圆之间的切线段
            perimeter += u.dis(v);
        }
    }

    return perimeter;

    // // (A) 切点多边形面积 (鞋带公式)
    // Real poly_area = 0;
    // for (int i = 0; i < sz; i++) {
    //     poly_area += (hull[i] ^ hull[(i + 1) % sz]);
    // }
    // total_area += abs(poly_area) / 2.0;
    //
    // // (B) 加上弓形面积 (Bulges)
    // for (int i = 0; i < sz; i++) {
    //     Point u = hull[i];
    //     Point v = hull[(i + 1) % sz];
    //
    //     // 如果相邻两个点属于同一个圆，说明中间有一段圆弧
    //     if (u.id == v.id) {
    //         Real r = circs[u.id].r;
    //         Point center = circs[u.id].c;
    //
    //         // 计算两个半径向量的夹角 theta
    //         // 凸包上的圆弧一定是劣弧（除非只有一个圆），且方向一致
    //         Real theta = (u - center).ang(v - center);
    //
    //         // 弓形面积 = 扇形 - 三角形
    //         // S = 0.5 * r^2 * (theta - sin(theta))
    //         total_area += 0.5 * r * r * (theta - sin(theta));
    //     }
    // }
    //
    // return total_area;
}

// 多边形切割
// 保留直线 l 左侧的部分 (toleft >= 0 的半平面)
// 适用于凸多边形，输入多边形按逆时针顺序存储
// 复杂度 O(n)
Polygon convex_cut(const Polygon &poly, const Line &l)
{
    vector<Point> res;
    const auto &p=poly.p;
    if (p.empty()) return {res};
    for (size_t i=0;i<p.size();i++)
    {
        const Point u=p[i],v=p[poly.nxt(i)];
        const int d1=l.toleft(u),d2=l.toleft(v);
        // d >= 0 表示点在半平面内 (在左侧或直线上)
        if (d1>=0)
        {
            if (d2>=0) res.push_back(v);      // in -> in
            else res.push_back(l.inter({u,v-u})); // in -> out
        }
        else if (d2>=0)                       // out -> in
        {
            res.push_back(l.inter({u,v-u}));
            res.push_back(v);
        }
    }
    // 过滤掉极其接近的点（可选，视题目精度要求而定）
    // vector<Point> final_res;
    // for(const auto &pt : res)
    //    if(final_res.empty() || !(final_res.back() == pt)) final_res.push_back(pt);
    // if(!final_res.empty() && final_res.back() == final_res[0]) final_res.pop_back(); /*去重首尾*/
    // return {final_res};

    return {res};
}

// ==========================================
// [多直线剪裁函数]
// ==========================================
// 功能：使用多条裁剪线(lines)裁剪主线段(s)，保留所有直线左侧(toleft>=0)的部分
// 核心原理：Liang-Barsky 算法 (参数化裁剪)，避免反复生成几何点带来的精度与性能损耗
// 复杂度：O(N) 时间, O(1) 空间
// 返回：
//   - vector<Segment>：若被完全裁掉返回空；否则返回包含 1 条线段的 vector
// ==========================================
vector<Segment> clip_segment(const Segment &s, const vector<Line> &lines) {
    // 初始参数区间 [0, 1]
    T t0 = 0, t1 = 1;
    Point v = s.b - s.a; // 线段方向向量

    for (const auto &l : lines) {
        // 我们需要满足约束: l.toleft( s.a + t*v ) >= 0
        // 展开: l.v ^ (s.a + t*v - l.p) >= 0
        // 整理得: (l.v ^ (s.a - l.p)) + t * (l.v ^ v) >= 0

        T numer = l.v ^ (s.a - l.p); // s.a 相对于 l 的位置 (toleft值)
        T denom = l.v ^ v;           // 两个方向向量的叉积

        // Case 1: 线段与裁剪线平行 (denom ≈ 0)
        if (abs(denom) <= eps) {
            // 平行且在右侧 (numer < 0)，则全被裁掉
            if (numer < -eps) return {};
            // 平行且在左侧，无限制，继续
        }
        // Case 2: 相交
        else {
            T t = -numer / denom;
            if (denom > 0) {
                // denom > 0: 对应 "入点" (从无效区进入有效区，t >= val)，更新下界
                t0 = max(t0, t);
            } else {
                // denom < 0: 对应 "出点" (从有效区离开到无效区，t <= val)，更新上界
                t1 = min(t1, t);
            }
        }
        // 剪枝：区间空集
        if (t0 > t1 + eps) return {};
    }

    // 构造结果
    // 只有当区间有效时才构造点，减少对象创建开销与中间误差
    Point new_a = (abs(t0) <= eps) ? s.a : (s.a + v * t0);
    Point new_b = (abs(t1 - 1) <= eps) ? s.b : (s.a + v * t1);

    return {{new_a, new_b}};
}
