---
title: 各棒を 1 以内だけ削って長方形面積の和を最大化する
documentation_of: ../../daily/algorithm/OneTrimStickRectangles.hpp
---

各棒を高々 1 だけ短くし、等長 2 本を 2 組使って正の辺長の長方形を作る。棒は使い捨てで余りも許す。 長方形の面積和の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_trimmed_rectangle_area(lengths)`。正確な答えが `uint64_t` に入らない場合は `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/OneTrimStickRectangles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_trimmed_rectangle_area(A{8,7,6,6,3})==42);
}
~~~

## 正当性と計算量

降順の最大棒とその次の差が 2 以上なら、最大棒を使う方法はない。差が 1 以下ならその 2 本を組にできる。別々の相手と組んでいた場合も、残る旧相手はともに次棒以下かつ次棒−1以上なので、なお互いに組める。新しい 2 組の短辺を降順に並べると、元の組の辺より成分ごとに短くならない。片方しか使わなかった場合も同様。得られた辺は大きい順に 2 本ずつ組むと積の和が最大（交換不等式）。

棒数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
