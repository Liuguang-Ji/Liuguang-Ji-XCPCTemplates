/*
LG模板https://www.luogu.com.cn/problem/P3805
SC模板https://www.starrycoding.com/problem/126
注意两个平台范围和输入形式不一样
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
const int N = 2.2e7 + 10;//LG上是 1.1e7 要大一点
const int MOD = 998244853;
const ll INF = 0x3f3f3f3f3f3f3f3f;

string exString(string str)
{
	string s = "$#";
	for (int i = 0; i < str.size(); ++i)
    {
        s += str[i];
        s += '#';
    }
	s += '^';
	return s;
}
vector<int> Manacher(string str)
{
	int n = str.size();
	string s = exString(str);
	vector<int> p(s.size(), 0);
	int c = 0, r = 0;
	for (int i = 1; i <= n * 2 + 1; ++i)
	{
		p[i] = 1;
		if(i < r)
			p[i] = min(p[2 * c - i], r - i);//复用
		while(s[i + p[i]] == s[i - p[i]])//部分暴力扩展
			++p[i];
		if (p[i] + i > r)
			r = p[i] + i, c = i;//扩展边界
	}
	return p;
}
int main()
{
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int n = 0;
	cin >> n;//洛谷上这里没有输入 n 注意一下
	string s;
	cin >> s;
	vector<int> p = Manacher(s);
	cout << *max_element(p.begin(), p.end() ) - 1 << '\n';
	return 0;
}