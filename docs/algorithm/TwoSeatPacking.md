---
title: 容量制限のある 2 人乗りボートに詰める
documentation_of: ../../daily/algorithm/TwoSeatPacking.hpp
---

各品物の重さと容量 $C$ が与えられる。各容器には 2 品まで入れられ、合計は $C$ 以下とする。 すべてを入れる最小容器数を求める。

## API

名前空間は `eez::daily`。`minimum_two_seat_containers(weights,capacity)`。単独でも入らない品があれば `nullopt`。容量は 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoSeatPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_two_seat_containers(A{2,3,7,8},10)==2);
}
~~~

## 正当性と計算量

最重量品と最軽量品が同乗できなければ、最重量品は必ず単独。できるならその 2 品を組にしてよい。もし両者が別々の相手と組んでいても、残された 2 品の組は最重量品の元の組以下の重量にできる（最軽量品の元相手は最重量品以下）。この交換で組数は減らない。

品数 $N$ に対し時間 $O(N\log N)$、追加空間 $O(N)$。
