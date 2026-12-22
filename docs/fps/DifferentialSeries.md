---
title: 一階微分方程式と三角関数の形式的冪級数
documentation_of: ../../daily/fps/DifferentialSeries.hpp
---

## 問題

初期値と微分方程式から、解の先頭 n 項を求める。法 998244353 上で三角関数と逆三角関数のマクローリン展開も計算できる。

## API

名前空間は `eez::daily::fps998`。係数は低次順。n は結果の長さ。

- `linear_ode(a,b,y0,n)` は $$y'=ay+b$$、$y(0)=y_0$ を積分因子で解く。
- `riccati(a,b,c,y0,n)` は $$y'=a+by+cy^2$$ を解く。
- `solve_ode(eval,y0,n)` は $$y'=F(x,y)$$ を Newton 法で解く。`eval(y,m)` は現在の近似解を長さ m で受け取り、F と y による偏微分をそれぞれ次数 m 未満で評価し、`std::pair<Series,Series>` として返す。F は初期値の周りで形式展開できること。微分項や未来の係数には依存できない。
- `sincos(f,n)` は正弦と余弦の組。`tangent(f,n), arcsine(f,n), arctangent(f,n)` は正接、逆正弦、逆正接を返す。いずれも f の定数項は 0。

## 計算量

標準の演算は $O(n\\log n)$ 時間、$O(n)$ 追加領域。各畳み込みの全長は $2^{23}$ 以下。
solve_ode は精度倍化ごとに 1 回ずつ eval を呼ぶため、その合計時間・作業領域が別途必要。

## 使用例

~~~cpp
#include "daily/fps/DifferentialSeries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    auto y=riccati({1},{},{1},0,10);
    assert(y==tangent({0,1},10));
    auto z=solve_ode([](const Series& u,std::size_t m) {
        auto e=u.exp(m);
        return std::pair{e,e};
    },0,10);
    assert(z==-Series({1,-1}).log(10));
}
~~~
