---
title: 整数区間上の離散凸最小値
documentation_of: ../../daily/optimization/DiscreteConvexMinimum.hpp
---

## 問題

閉整数区間 \([L,R]\) と、隣接差分が非減少な関数が与えられる。最小値をとる整数の範囲を求める。

## API

`discrete_convex_minimum(lo,hi,f)`

`first,last` は最小点の両端、`value` は最小値。端点は符号付き 64 ビット整数。
関数値は比較だけできればよく、値の差を計算しない。\(L\le R\) は必須。
最小区間より前で厳密減少し、その後で厳密増加する関数にも使える。凸性やこの前提は検査しない。

## 計算量

評価 \(O(\log(R-L+2))\) 回、追加領域 \(O(1)\)。

## 使用例

~~~cpp
#include "daily/optimization/DiscreteConvexMinimum.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto r=eez::daily::discrete_convex_minimum(-20,50,[](auto x) {
        return x<3?3-x:x>8?x-8:0;
    });
    assert(r.first==3 && r.last==8 && r.value==0);
}
~~~
