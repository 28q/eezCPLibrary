---
title: 下降位置をちょうど指定した順列数
documentation_of: //daily/math/DescentSetPermutationCount.hpp
---

## 問題

長さ \(n\) と、値が前の位置より小さくなる添字の集合が与えられる。その位置でのみ下降する順列の個数を求める。

## API

`descent_set_permutation_count<T>(n,descents[,choose])`

下降位置は \(1\le i<n\) で \(p_{i-1}>p_i\) を表す。昇順で重複のない添字列を渡す。
デフォルトは Pascal の加法だけで二項係数を作るため、合成数法でも使える。
`choose` 付きは前計算済み二項係数を利用でき、\(d\) は下降位置の個数。
長さ 0 の空順列は 1 通り。

## 計算量

照会付きは時間 \(O((d+1)^2)\) と二項係数照会、領域 \(O(d+1)\)。Pascal 版は追加時間 \(O((n+1)^2)\)、領域 \(O(n+1)\)。

## 使用例

~~~cpp
#include "daily/math/DescentSetPermutationCount.hpp"
#include <cassert>
int main() {
    const std::vector<std::size_t> d{1};
    assert(eez::daily::descent_set_permutation_count<long long>(3,d)==2);
}
~~~
