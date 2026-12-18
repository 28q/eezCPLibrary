---
title: 重み付き非交差マッチング
documentation_of: ../../daily/dp/WeightedNoncrossingMatching.hpp
---

## 問題

順序付きの点列と、許可された組の重みが与えられる。弧が交差しないマッチングで重み和を最適化する。

## API

`weighted_noncrossing_matching<T>(n,weight,perfect[,zero,better])`

`weight(i,j)` は \(i<j\) の重みを `optional` で返す。空なら組を禁止する。
`perfect=true` はすべての点を使用する。偽なら未使用点を許す。解がないときは `nullopt`、あれば重みと組を返す。
既定は最小化。最大化には `std::greater<T>` を渡せる。比較は同じ値の加算で順序を保つものを使い、中間値が表せる型を選ぶ。

[競プロ典型90問 019: Pick Two](https://atcoder.jp/contests/typical90/tasks/typical90_s) は完全マッチングの具体例。

## 計算量

時間 \(O(n^3)\)、領域 \(O(n^2)\)。

## 使用例

~~~cpp
#include "daily/dp/WeightedNoncrossingMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto p=eez::daily::weighted_noncrossing_matching<long long>(4,[](auto i,auto j) {
        return std::optional<long long>((i+j==3)?0:5);
    },true).value();
    assert(p.cost==0 && p.pairs.size()==2);
}
~~~
