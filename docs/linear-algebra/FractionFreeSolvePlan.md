---
title: 整数行列の分数なし連立方程式
documentation_of: ../../daily/linear-algebra/FractionFreeSolvePlan.hpp
---

## 問題

正方整数行列と複数の右辺に対して、各連立方程式の有理解を分子列と共通分母で求める。

## API

- `FractionFreeSolvePlan<Int>(A)`: 正方の整数行列を消去する。不正な形状は std::invalid_argument。
- `determinant()`: 元の行列の符号付き行列式。空行列の行列式は 1。
- `solve(b)`: 各座標を numerators[i] / denominator で返す。
  共通分母は \\(|\det A|\\) で、約分しない。特異行列は解の有無を判定せず std::nullopt。
  右辺サイズが不正なら std::invalid_argument。

途中値まで正確な符号付き整数型を使う。固定幅型の範囲は検査しない。
法付き整数や浮動小数点数を使う API ではない。

## 計算量

\\(N\\) 次正方行列で前計算 \\(O(N^3)\\)、各右辺 \\(O(N^2)\\)、保存領域 \\(O(N^2)\\)。
整数のビット長は含まない。Bareiss の小行列式の恒等式により、
拡大行列でも直前の主成分での除算は割り切れる。
最後の後退代入は \\(|\det A|\\) 倍された有理解を求めるため、Cramer の公式から全座標が整数になる。

## 使用例

~~~cpp
#include "daily/linear-algebra/FractionFreeSolvePlan.hpp"
#include <cassert>
int main() {
    const eez::daily::FractionFreeSolvePlan<long long> plan({ {2,0},{0,3} });
    auto s=plan.solve({1,1});
    assert(s&&s->denominator==6&&s->numerators[0]==3&&s->numerators[1]==2);
}
~~~
