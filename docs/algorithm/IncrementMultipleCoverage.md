---
title: 指定した各数の倍数が一つ以上現れるよう単位加算する
documentation_of: ../../daily/algorithm/IncrementMultipleCoverage.hpp
---

非負整数列を一点ずつ 1 増やす。少数の指定値のそれぞれについて、少なくとも一要素がその倍数となるまでの最少操作数を求める。

## API

`eez::daily::increment_multiple_coverage(a,targets)`

同じ要素が複数の指定値を兼ねてもよい。列が空で未達の指定値があれば nullopt。 指定値は正、入力上限 8 個、全体の最小公倍数は $10^{18}$ 以下。指定なしは 0 手。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N3^T+T2^T)$ 時間、$O(2^T)$ 空間（$T$ は異なる指定値数、64 ビット演算）。

## 使用例

~~~cpp
#include "daily/algorithm/IncrementMultipleCoverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=increment_multiple_coverage({5,7},{3,4}); assert(q && *q==2);
}
~~~

## 成立する理由

一要素で担当する集合を固定すると、次の最小公倍数の倍数まで進むのが最適。既に充足した集合を状態にし、残る集合の各部分集合をこの要素に割り当てる。

**関連問題：** [ARC166B](https://atcoder.jp/contests/arc166/tasks/arc166_b)
