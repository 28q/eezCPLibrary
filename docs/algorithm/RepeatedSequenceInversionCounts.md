---
title: 同じ列を指定回数だけ連結した転倒数を計算する
documentation_of: ../../daily/algorithm/RepeatedSequenceInversionCounts.hpp
---

固定した整数列 $A$ を $K$ 回連結した列における、左の値が右より厳密に大きい添字対の数を求める。

## API

`eez::daily::RepeatedSequenceInversionCounts(a)`

count(k) は $10^9+7$ で割った非負剰余。連結後の列を実体化しない。 重複値を許し、$K=0$ なら 0。複数の $K$ に再利用できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$ 時間・$O(N)$ 作業空間、その後は $O(1)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedSequenceInversionCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RepeatedSequenceInversionCounts q({2,1}); assert(q.count(3)==6);
}
~~~

## 成立する理由

同じコピー内の転倒は元の転倒数の $K$ 倍。異なる二コピー間の転倒は、元列で大小が異なる二点を選ぶ数に等しく、コピーの組ごとに同じ。その係数は $\binom K2$。

**関連問題：** [JSC2019予選B](https://atcoder.jp/contests/jsc2019-qual/tasks/jsc2019_qual_b)
