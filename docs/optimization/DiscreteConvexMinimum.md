---
title: 整数区間上の離散凸最小値
documentation_of: ../../daily/optimization/DiscreteConvexMinimum.hpp
---

## 問題

閉整数区間 \([L,R]\) と、隣接差分が非減少な関数が与えられる。最小値と、最小値をとる整数の閉区間を求める。

## API

`discrete_convex_minimum(lo,hi,f)`

`first,last` は最小点の両端、`value` は最小値。端点は符号付き 64 ビット整数。
関数値の順序には `operator<` を使い、値の差は計算しない。呼び出すたびに評価値が変わる関数や NaN を返す関数は前提を満たさない。\(L>R\) は `std::invalid_argument`。
最小区間より前で厳密減少し、その後で厳密増加する関数にも使える。凸性やこの前提は検査しない。

## 計算量

要素数を数学上の整数 \(Q=R-L+1\) とする。\(Q\ge2\) で評価 \(O(\log Q)\) 回、追加領域 \(O(1)\)。\(Q=1\) は評価1回。区間長自体は型に収まらなくてもよく、符号付き64ビット全域も指定できる。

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
