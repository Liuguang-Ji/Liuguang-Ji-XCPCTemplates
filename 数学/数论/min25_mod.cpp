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

ll norm(ll x) { return (x % MOD + MOD) % MOD; }
ll qpow(ll a, ll b)
{
    ll r = 1;
    for (a = norm(a); b; b >>= 1, a = a * a % MOD)
        if (b & 1)
            r = r * a % MOD;
    return r;
}

struct Min25
{
    ll n, s;
    vector<ll> w, ans;
    vector<int> id1, id2;
    int id(ll x) const { return x <= s ? id1[x] : id2[n / x]; }
    // c[d] 为 f(p) 中 p^d 的系数；f(p,e,pe) 返回 f(p^e)。
    Min25(ll n, vector<ll> c, function<ll(ll, int, ll)> f) : n(n)
    {
        assert(n >= 0 && 2 <= MOD && MOD <= INT_MAX);
        if (!n)
            return;
        if (c.empty())
            c.push_back(0);
        for (ll &x : c)
            x = norm(x);
        while (c.size() > 1 && !c.back())
            c.pop_back();
        int D = (int)c.size() - 1;
        assert(D + 1 < MOD); // MOD 必须是质数。
        // 自动计算 sum_{i=1}^x i^d。
        vector<ll> fac(D + 2, 1), ifac(D + 2);
        vector<vector<ll>> y(D + 1, vector<ll>(D + 2));
        for (int i = 1; i <= D + 1; ++i)
        {
            fac[i] = fac[i - 1] * i % MOD;
            ll pw = 1;
            for (int d = 0; d <= D; ++d, pw = pw * i % MOD)
                y[d][i] = (y[d][i - 1] + pw) % MOD;
        }
        ifac[D + 1] = qpow(fac[D + 1], MOD - 2);
        for (int i = D + 1; i; --i)
            ifac[i - 1] = ifac[i] * i % MOD;
        auto sum_pow = [&](ll x, int d)
        {
            int m = d + 1;
            x %= MOD;
            if (x <= m)
                return y[d][x];
            vector<ll> pre(m + 2, 1), suf(m + 2, 1);
            for (int i = 0; i <= m; ++i)
                pre[i + 1] = pre[i] * norm(x - i) % MOD;
            for (int i = m; i >= 0; --i)
                suf[i] = suf[i + 1] * norm(x - i) % MOD;
            ll res = 0;
            for (int i = 0; i <= m; ++i)
            {
                ll t = y[d][i] * pre[i] % MOD * suf[i + 1] % MOD * ifac[i] % MOD * ifac[m - i] % MOD;
                res = norm(res + ((m - i) & 1 ? -t : t));
            }
            return res;
        };
        s = sqrtl(n);
        while (s + 1 <= n / (s + 1))
            ++s;
        while (s > n / s)
            --s;
        assert(s <= (INT_MAX - 2) / 2);
        id1.resize(s + 1);
        id2.resize(s + 1);
        vector<int> p;
        vector<bool> vis(s + 1);
        for (int i = 2; i <= s; ++i)
        {
            if (!vis[i])
                p.push_back(i);
            for (int x : p)
            {
                if (1ll * i * x > s)
                    break;
                vis[i * x] = true;
                if (i % x == 0)
                    break;
            }
        }
        for (ll l = 1; l <= n;)
        {
            ll v = n / l;
            (v <= s ? id1[v] : id2[n / v]) = (int)w.size();
            w.push_back(v);
            if (v == 1)
                break;
            l = n / v + 1;
        }
        int q = (int)w.size(), pc = (int)p.size();
        vector<vector<ll>> g(D + 1, vector<ll>(q));
        vector<vector<ll>> sp(D + 1, vector<ll>(pc + 1));
        vector<ll> pref(pc + 1);
        ans.assign(q, 0);
        for (int d = 0; d <= D; ++d)
            for (int i = 0; i < q; ++i)
                g[d][i] = norm(sum_pow(w[i], d) - 1);
        // 筛出各次幂的质数前缀和。
        for (int j = 0; j < pc; ++j)
        {
            ll pw = 1;
            pref[j + 1] = pref[j];
            for (int d = 0; d <= D; ++d, pw = pw * p[j] % MOD)
            {
                sp[d][j + 1] = (sp[d][j] + pw) % MOD;
                pref[j + 1] = (pref[j + 1] + c[d] * pw) % MOD;
                for (int i = 0; i < q && 1ll * p[j] * p[j] <= w[i]; ++i)
                    g[d][i] = norm(g[d][i] - pw *
                                                 norm(g[d][id(w[i] / p[j])] - sp[d][j]) % MOD);
            }
        }
        for (int d = 0; d <= D; ++d)
            for (int i = 0; i < q; ++i)
                ans[i] = (ans[i] + c[d] * g[d][i]) % MOD;
        // 逆序补回合数；fp[e+1] 补上纯质数幂。
        for (int j = pc - 1; j >= 0; --j)
        {
            vector<ll> pe{1}, fp{1};
            for (ll v = p[j], e = 1;; ++e)
            {
                pe.push_back(v);
                fp.push_back(norm(f(p[j], (int)e, v)));
                if (v > n / p[j])
                    break;
                v *= p[j];
            }
            assert(fp[1] == norm(pref[j + 1] - pref[j]));
            for (int i = 0; i < q && 1ll * p[j] * p[j] <= w[i]; ++i)
                for (int e = 1; e + 1 < (int)pe.size() && pe[e + 1] <= w[i]; ++e)
                    ans[i] = (ans[i] + fp[e] * norm(ans[id(w[i] / pe[e])] - pref[j + 1]) % MOD + fp[e + 1]) % MOD;
        }
    }
    ll sum() const { return n ? (ans[0] + 1) % MOD : 0; }
};
void solve()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    Min25 solver(n, {0, -1, 1}, [](ll, int, ll pe)
    {
        ll x = pe % MOD;
        return x * (x - 1) % MOD; 
    });
    cout << solver.sum() << '\n';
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
/*
Min25 使用说明（对应当前的 ll + 全局 MOD 版本）

【1. 这个模板计算什么】
计算 F(n) = sum_{i=1}^n f(i) mod MOD。

用法：
    Min25 solver(n, c, prime_power);
    ll answer = solver.sum();

构造对象时就完成全部预处理，sum() 只读取答案。
答案已经包含 f(1)=1，不要再加一；n=0 时返回 0。
同一个对象的求和上界和函数固定，换 n 或换 f 要重新构造。
sum() 不接受参数，不能用 solver.sum(m) 查询另一上界。

【2. 使用前提】
① f 是积性函数，且 f(1)=1：
      gcd(a,b)=1 时，f(a*b)=f(a)*f(b)。
   不要求完全积性，一般不能把 f(p^e) 写成 f(p)^e。

② 在所有质数 p 处，f(p) 能写成同一个固定低阶多项式：
      f(p)=c[0]+c[1]*p+c[2]*p^2+...+c[D]*p^D。
   支持常数项、负系数、缺项，以及高于二次的低阶多项式。
   若 f(p) 按 p 的余数或某些特殊质数分类，本版本不能直接套用。

③ 能快速计算 f(p^e)。只要求质数处是低阶多项式，
   不要求质数幂处也具有固定低阶多项式形式。

④ MOD 必须是质数，且 D+1 < MOD <= INT_MAX。
   前一个限制用于幂和插值，后一个限制保证模乘能放进 ll。
   不要求 n < MOD。代码的 assert 不会判断 MOD 是否为质数。

⑤ n 是非负 ll，实际可处理规模受时间、内存和索引限制。
   数组动态分配，火车头里的 N 不决定模板的数组容量。

【3. 系数数组 c 怎么填】
c[d] 是 p^d 的系数，必须从低次到高次排列，缺项补零。

    f(p)=p^2-p      -> {0,-1,1}
    f(p)=p-1        -> {-1,1}
    f(p)=2          -> {2}
    f(p)=p^3        -> {0,0,0,1}

这里只填写 f 在质数处的表达式，不是所有整数处的表达式。
系数可以直接写负数，模板会取模并归一化。
空数组或全零数组表示 f(p)=0，但不表示 f(p^e) 全为 0。
尾部零系数会自动删除，无需手写各次幂的初始求和公式。

【4. 回调 prime_power 怎么写】
签名：ll prime_power(ll p, int e, ll pe)。

    p  ：当前质数。
    e  ：指数，从 1 开始。
    pe ：已经计算好的真实整数 p^e，尚未取模，且 pe<=n。

返回 f(p^e) 的模意义下取值；可以返回负数，模板会归一化。
不需要重新计算 p^e，也不需要处理 e=0 或 f(1)。
e=1 时必须与系数数组给出的 f(p) 一致。
模板会检查预处理的小质数处是否一致，但其余质数仍由你保证。
回调应只由参数和固定配置决定，不要依赖调用次数或先后顺序。
需要额外参数时，可用 lambda 值捕获，例如 [k](...)。

注意：返回值最终取模，不能挽救取模之前的整数溢出。
计算 pe*(pe-1) 时，应先令 x=pe%MOD，再算 x*(x-1)%MOD。
若用 lll 计算中间值，也应先取模，再转回 ll 返回。

【5. 换题时的步骤】
第一步：写出 f(p) 和 f(p^e)，确认积性和 f(1)=1。
第二步：按 f(p) 填系数数组 c。
第三步：按 f(p^e) 写回调，检查 e=1 的一致性。
第四步：把全局 MOD 改为题目要求的模数。
第五步：构造 Min25 对象，输出 solver.sum()。

【6. 常见函数的完整构造示例】
下面各例按需选用，n 为求和上界。

// P5325 的函数：f(p^e)=p^e*(p^e-1)。
// 提交 P5325 时，MOD 应为 1000000007。
Min25 solver(n, {0,-1,1}, [](ll, int, ll pe) -> ll {
    ll x = pe % MOD;
    return x * (x - 1) % MOD;
});

// 欧拉函数
Min25 phi(n, {-1,1}, [](ll p, int, ll pe) -> ll {
    return (pe / p) % MOD * ((p - 1) % MOD) % MOD;
});
// pe/p 必须先做整数除法，不能换成模意义下除以 p。
// 当 p 等于 MOD 时，p 的模逆元不存在，整数除法仍然正确。

// 莫比乌斯函数
Min25 mu(n, {-1}, [](ll, int e, ll) -> ll {
    return e == 1 ? -1 : 0;
});

// 约数个数：tau(p)=2，tau(p^e)=e+1。
Min25 tau(n, {2}, [](ll, int e, ll) -> ll {
    return e + 1;
});

// f(m)=m^3：展示二次以上多项式的使用。
Min25 cube(n, {0,0,0,1}, [](ll, int, ll pe) -> ll {
    return qpow(pe, 3);
});

// 完全平方数指示函数：质数处为 0，偶数指数时为 1。
Min25 square(n, {0}, [](ll, int e, ll) -> ll {
    return e % 2 == 0;
});

【7. 容易出错的地方】
① 系数数组只负责质数贡献，回调负责质数幂贡献，不能只改其中一个。
② 不要把题目的 f(p^e) 公式直接当成任意整数处的 f(m) 公式。
③ f(1)=1 由模板处理。若只求 i=2..n，n>=1 时用 norm(sum()-1)；
   n=0 时答案仍为 0，不能减一。
④ 模意义下做除法，必须保证分母与 MOD 互质。
   例如约数和的几何级数公式，p%MOD==1 时应直接返回 e+1。
⑤ 两个积性函数的和一般不是积性函数。求它们的线性组合前缀和时，
   应分别运行模板，再组合答案，不要直接把系数和回调相加。
⑥ 求区间 [L,R] 的和（1<=L<=R），分别构造上界为 R、L-1 的对象，
   最后用 norm(F(R)-F(L-1))；构造两个对象也需要两次预处理。
⑦ 本模板固定使用全局 MOD，同一个程序内不能给不同对象指定不同模数。

【8. 时间与空间复杂度】
D 为质数处多项式的最高次数。若 D 固定且回调为 O(1)：
    构造：O(n^(3/4)/log n) 时间，O(sqrt n) 峰值空间。
    sum()：O(1) 时间，重复调用不会重新预处理。

保留次数因素，主要时间成本为：
    O((D+1)*n^(3/4)/log n + (D+1)^2*sqrt n)。
峰值空间为 O((D+1)*sqrt n + (D+1)^2)。
这些是 n 较大时的渐近估计，次数增加也会增加常数。
若回调不是 O(1)，需额外计入求值成本；每个需要的 f(p^e)
只预先计算一次，不会在每个 DP 转移中重复调用。

【9. 内部流程，使用时无需修改】
先在所有不同的 floor(n/k) 上求各次幂的质数前缀和，
按 c 组合成 sum_{p<=v} f(p)，再逆序枚举质数补回合数。
合数按最小质因子及其完整指数唯一分类，因此不会重复计数。
纯质数幂单独补上，最后统一加入 f(1)=1。
*/