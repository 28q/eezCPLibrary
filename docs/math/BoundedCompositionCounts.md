---
title: 上下限付き整数列の和ごとの個数
documentation_of: ../../daily/math/BoundedCompositionCounts.hpp
---

## 問題

各変数の整数区間 \([l_i,r_i]\) と上限 \(S\) が与えられる。各 \(s=0,\ldots,S\) について \(\sum_i x_i=s\) となる変数列を数える。

## API

`bounded_composition_counts<T>(ranges,max_sum)`

区間は非負整数で閉区間。戻り値の添字 \(s\) が和 \(s\) の通り数。
係数型には加算・減算が必要であり、法は素数でなくてよい。中間値や答えが固定幅整数の範囲を越えない型を選ぶ。
変数がない場合は和 0 のみ 1 通り。\(N\) は変数数。

## 計算量

時間 \(O((N+1)(S+1))\)、領域 \(O(S+1)\)

## 使用例

~~~cpp
#include "daily/math/BoundedCompositionCounts.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<std::pair<std::size_t,std::size_t>> ranges{ {1,2},{0,2} };
    const auto count=eez::daily::bounded_composition_counts<long long>(ranges,4);
    assert(count==std::vector<long long>({0,1,2,2,1}));
}
~~~

[AtCoder Educational DP Contest M: Candies](https://atcoder.jp/contests/dp/tasks/dp_m) はすべての下限を 0 にした例。
