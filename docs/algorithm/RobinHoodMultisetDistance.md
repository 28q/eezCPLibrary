---
title: 大きい要素から小さい要素への単位移送による多重集合変換
documentation_of: ../../daily/algorithm/RobinHoodMultisetDistance.hpp
---

非負整数の山の多重集合 $P,Q$ が与えられる。差が 2 以上の 2 山を選び、高い方から低い方へ 1 個移す。並べ替えは自由。 到達可能なら最小移動数を求める。

## API

名前空間は `eez::daily`。`robin_hood_multiset_distance(p,q)`。山数不一致、質量不一致、または到達不能なら `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RobinHoodMultisetDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(robin_hood_multiset_distance(A{8,2,0},A{4,4,2})==4);
}
~~~

## 正当性と計算量

降順に整列する。各操作で上位 $j$ 山の合計は増えないので、すべての累積和で元が目標以上、かつ総和一致が必要。これが成立すれば左から見て各不足を手前の余剰から補える。供給側 $i$ はまだ $p_i>q_i$、需要側 $j$ は $p_j<q_j$ で、$q_i\ge q_j$ より差は必ず 2 以上。これで初期余剰和と同じ手数で終了する。整列対応は交差を解消する交換により絶対差和を最小化し、1 手は絶対差和を高々 2 しか減らせないので、これより少ない手数はない。

山数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
