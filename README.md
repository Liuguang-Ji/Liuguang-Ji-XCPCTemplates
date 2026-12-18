
<div align="center">

# Liuguang-Ji-XCPCTemplates

### Liuguang_Ji 的算法竞赛模板库

![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus)
![XCPC](https://img.shields.io/badge/Contest-XCPC-orange)
![Templates](https://img.shields.io/badge/Templates-95-blue)
![Status](https://img.shields.io/badge/Status-Maintaining-brightgreen)

面向 ACM / ICPC / CCPC 等算法竞赛的个人 C++ 模板库。

记录算法学习，积累竞赛经验，持续整理与完善常用算法模板。

</div>

---

## 项目简介

本仓库用于整理和维护本人在算法竞赛学习、日常训练及赛前复习过程中积累的 C++ 算法模板。

目前包含 **6 大算法分类、95 个 C++ 代码文件**，涵盖数据结构、图论、字符串、数学、计算几何以及常用模板类。

希望将本仓库逐步建设为一个结构清晰、便于查阅、易于使用的个人算法竞赛知识库。

## 算法总览

| 算法分类 | 文件数量 | 主要内容 |
| :--- | :---: | :--- |
| [数据结构](./数据结构/) | 15 | 并查集、树状数组、线段树、莫队、分块 |
| [图论](./图论/) | 20 | 最短路、连通性、树论、欧拉路径 |
| [字符串](./字符串/) | 8 | KMP、Trie、AC 自动机、Manacher |
| [数学](./数学/) | 41 | 数论、组合数学、多项式、线性代数 |
| [计算几何](./计算几何/) | 5 | 二维几何、三维几何 |
| [模板类](./模板类/) | 6 | 取模类、矩阵类、分数类、高精度相关类型 |
| **合计** | **95** | 持续维护与更新 |

---

## 详细算法索引

点击对应的算法名称即可查看源代码。

<details>
<summary><b>数据结构（Data Structures）</b></summary>

### 并查集

- [普通并查集](./数据结构/并查集普通.cpp)
- [带权并查集](./数据结构/并查集带权.cpp)
- [可撤销并查集](./数据结构/并查集可撤销.cpp)

### 树状数组

- [树状数组模板 1](./数据结构/树状数组_1.cpp)
- [树状数组模板 3](./数据结构/树状数组_3.cpp)

### 线段树

- [单点修改线段树](./数据结构/线段树单点修改.cpp)
- [懒标记线段树](./数据结构/线段树懒标记.cpp)
- [动态开点线段树](./数据结构/线段树动态开点.cpp)

### 莫队算法

- [普通莫队](./数据结构/普通莫队.cpp)
- [带修改莫队](./数据结构/莫队带修.cpp)
- [树上莫队](./数据结构/莫队树上.cpp)

### 其他数据结构

- [01 Trie](./数据结构/01Trie.cpp)
- [ST 表](./数据结构/ST表.cpp)
- [分块](./数据结构/分块.cpp)
- [LineContainer](./数据结构/LineContainer.cpp)

</details>

<details>
<summary><b>图论（Graph Theory）</b></summary>

### 最短路

- [Dijkstra](./图论/最短路/Dijkstra算法.cpp)
- [Bellman-Ford](./图论/最短路/Bellman_Ford算法.cpp)
- [SPFA](./图论/最短路/SPFA算法.cpp)
- [Johnson](./图论/最短路/Johnson算法.cpp)

### 图的连通性

- [Tarjan 强连通分量及缩点](./图论/图的连通性/tarjan强连通分量及缩点.cpp)
- [割点与点双连通分量](./图论/图的连通性/tarjan割点与点双连通分量.cpp)
- [割边与边双连通分量](./图论/图的连通性/tarjan割边与边双连通分量.cpp)
- [无向图割点与割边](./图论/图的连通性/tarjan无向图割点割边.cpp)

### 树论

- [LCA 与树上倍增](./图论/树论/LCA和树上倍增.cpp)
- [Tarjan LCA](./图论/树论/LCA_tarjan算法.cpp)
- [基于 DFN 的 O(1) LCA](./图论/树论/LCA基于dfn的O%281%29查询.cpp)
- [LCA + 树链剖分 + 线段树](./图论/树论/LCA%2B树剖%2B线段树.cpp)
- [Kruskal 重构树](./图论/树论/Kruskal重构树.cpp)
- [树上启发式合并](./图论/树论/树上启发式合并.cpp)
- [虚树](./图论/树论/虚树.cpp)

### 其他图论算法

- [2-SAT](./图论/2sat.cpp)
- [匈牙利算法](./图论/匈牙利算法.cpp)
- [无向图三元环计数](./图论/无向图三元环计数.cpp)
- [无向图欧拉路径](./图论/欧拉路径无向图.cpp)
- [有向图欧拉路径](./图论/欧拉路径有向图.cpp)

</details>

<details>
<summary><b>字符串（String）</b></summary>

- [KMP 算法](./字符串/KMP算法.cpp)
- [扩展 KMP / Z 算法](./字符串/扩展KMP_Z算法.cpp)
- [Trie 字典树](./字符串/Trie树_字典树.cpp)
- [Manacher 算法](./字符串/Manacher算法.cpp)
- [字符串哈希](./字符串/字符串哈希.cpp)
- [AC 自动机 — 无优化](./字符串/AC自动机%28无优化%29.cpp)
- [AC 自动机 — 通用优化](./字符串/AC自动机%28通用优化%29.cpp)
- [AC 自动机 — 通用优化与拓扑](./字符串/AC自动机%28通用优化%20%2B%20拓扑%29.cpp)

</details>

<details>
<summary><b>数学（Mathematics）</b></summary>

### 数论

- [快速乘与快速幂](./数学/数论/快速乘和快速幂.cpp)
- [扩展中国剩余定理 exCRT](./数学/数论/exCRT.cpp)
- [BSGS](./数学/数论/BSGS.cpp)
- [BSGS 调参版](./数学/数论/BSGS调参.cpp)
- [扩展 BSGS](./数学/数论/exBSGS.cpp)
- [Pollard-Rho 分解超大数](./数学/数论/PollardRho分解超大数.cpp)
- [质数判定与 Pollard-Rho](./数学/数论/质数判定与PollardRho.cpp)
- [欧拉筛](./数学/数论/素数欧拉筛.cpp)
- [欧拉筛与全体数论函数](./数学/数论/素数欧拉筛全体数论函数.cpp)
- [单点欧拉函数与扩展欧拉定理](./数学/数论/单点欧拉函数与扩展欧拉定理.cpp)
- [杜教筛](./数学/数论/杜教筛.cpp)
- [Min_25 筛](./数学/数论/min25_template.cpp)
- [Min_25 筛取模版本](./数学/数论/min25_mod.cpp)
- [原根求法 O(n log n)](./数学/数论/原根求法_O%28nlogn%29.cpp)
- [原根求法 O(n log log log n)](./数学/数论/原根求法_O%28nlogloglogn%29.cpp)
- [乘法逆元 — 快速幂](./数学/数论/逆元_乘法快速幂.cpp)
- [乘法逆元 — 扩展欧几里得](./数学/数论/逆元_扩展欧几里得.cpp)
- [逆元数组 O(n) 线性递推](./数学/数论/逆元数组O%28n%29线性递推.cpp)
- [逆元 O(1) 在线查询](./数学/数论/逆元O%281%29在线.cpp)

### 组合数学

- [组合数 O(n) 初始化](./数学/组合数学/组合数O%28n%29初始化.cpp)
- [Lucas 定理](./数学/组合数学/Lucas定理_组合数取模.cpp)
- [扩展 Lucas 定理](./数学/组合数学/exLucas.cpp)
- [康托展开](./数学/组合数学/康托展开.cpp)
- [逆康托展开](./数学/组合数学/逆康托展开.cpp)
- [约瑟夫环问题](./数学/组合数学/约瑟夫环问题.cpp)

### 多项式

- [FFT](./数学/多项式/FFT.cpp)
- [NTT](./数学/多项式/NTT.cpp)
- [NTT 卡常版](./数学/多项式/NTT卡常.cpp)
- [MTT](./数学/多项式/MTT.cpp)
- [任意模数多项式](./数学/多项式/any_mod_poly.cpp)
- [多项式综合模板](./数学/多项式/多项式.cpp)
- [多项式更新版模板](./数学/多项式/poly_template_refreshed.cpp)
- [jiangly 多项式模板](./数学/多项式/jiangly多项式.cpp)
- [拉格朗日插值 — 朴素版](./数学/多项式/拉格朗日插值朴素版.cpp)
- [拉格朗日插值 — 连续点](./数学/多项式/拉格朗日插值连续点.cpp)
- [拉格朗日插值 — 重心法](./数学/多项式/拉格朗日插值重心.cpp)

### 线性代数

- [高斯消元 — 加法方程组](./数学/线性代数/高斯消元_加法方程组.cpp)
- [高斯消元 — 同余方程组](./数学/线性代数/高斯消元_同余方程组.cpp)
- [高斯消元 — 异或方程组](./数学/线性代数/高斯消元_异或方程组.cpp)
- [线性基及还原方案](./数学/线性代数/线性基朴素%2B前缀%2B还原方案.cpp)

### 数值计算

- [自适应辛普森法](./数学/自适应辛普森法.cpp)

</details>

<details>
<summary><b>计算几何（Computational Geometry）</b></summary>

- [Geometry](./计算几何/geometry.cpp)
- [cold_beans 修订版几何模板](./计算几何/re-editing_by_cold_beans_geometry.cpp)
- [二维计算几何](./计算几何/二维几何.cpp)
- [三维计算几何](./计算几何/三维几何.cpp)
- [三维计算几何综合模板](./计算几何/三维几何模板%20%281%29.cpp)

</details>

<details>
<summary><b>常用模板类（Template Classes）</b></summary>

- [__int128 自定义与库函数重载](./模板类/__int128自定义和库函数重载.cpp)
- [取模类](./模板类/取模类.cpp)
- [丁氏取模类](./模板类/丁氏取模类.cpp)
- [分数类](./模板类/分数类.cpp)
- [复数类](./模板类/复数类.cpp)
- [矩阵类](./模板类/矩阵类.cpp)

</details>

---

## 使用方法

### 在线查阅

通过上方算法索引进入对应分类，点击模板名称即可查看具体实现。

### 下载仓库

点击仓库页面的 **Code → Download ZIP**，下载并解压后即可在本地查看。

也可以使用 Git 克隆：

```bash
git clone https://github.com/Liuguang-Ji/Liuguang-Ji-XCPCTemplates.git
```

### 使用说明

1. 根据题目要求选择合适的算法模板。
2. 阅读模板注释，了解参数含义与使用条件。
3. 根据题目实际情况调整代码。
4. 通过本地测试或 OJ 在线评测验证正确性。

仓库中包含独立程序及需要集成到题解中的代码片段，编译环境与 C++ 标准要求以具体模板为准。

不同版本的算法模板可能具有不同的适用范围、时间复杂度和常数表现，请结合实际情况使用。

## 交流与贡献

本仓库仍在持续更新与完善。

如果你发现模板中存在错误、边界问题，或者有更优秀的算法实现，欢迎参与交流与改进。

- [Issues](https://github.com/Liuguang-Ji/Liuguang-Ji-XCPCTemplates/issues)：反馈问题与提出建议。
- [Pull Requests](https://github.com/Liuguang-Ji/Liuguang-Ji-XCPCTemplates/pulls)：提交代码改进。
- Star：收藏仓库，支持项目维护。
- Fork：创建个人副本，便于进一步学习和维护。

## 声明与致谢

本仓库主要用于算法学习、竞赛训练及个人知识积累。

感谢算法竞赛社区中的优秀选手及开发者提供的算法知识、题解和代码实现。

其中部分模板参考了其他作者的实现，相关代码应保留原作者署名，并遵守其原始许可证及版权声明。

模板的正确性和适用范围需要结合实际题目进行验证。

## 开源协议

本仓库中作者有权授权的 MIT 许可内容，参见 [LICENSE](./LICENSE)。第三方代码的许可与授权以其原始权利声明为准。

---

<div align="center">

**记录每一次思考，积累每一份成长。**

如果本项目对你的算法竞赛学习有所帮助，欢迎点亮 ⭐ Star！！

[GitHub 主页](https://github.com/Liuguang-Ji)

</div>
