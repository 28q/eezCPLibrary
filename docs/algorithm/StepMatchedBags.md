---
title: 固定差の加減算と自由な順序変更による多重集合変換
documentation_of: ../../daily/algorithm/StepMatchedBags.hpp
---

多重集合 $P,Q$ の各個体に、固定の幅 $h$ の加算または減算を繰り返せる。非負範囲を保つ。 到達可能なら最小手数を返す。

## API

名前空間は `eez::daily`。`minimum_step_bag_moves(p,q,step,increase_only=false)`。単調増加のみのモードも選べる。要素数不一致または不可能は `nullopt`。幅 0 は同一袋のみ 0 手。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/StepMatchedBags.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_step_bag_moves(A{1,8,3},A{5,4,3},2)==4);
}
~~~

## 正当性と計算量

各個体の剰余は変わらないから、まず剰余で分ける。各クラスを昇順に対応させると、絶対差の和の交差は交換で解消できる。増加限定でも、可能な交差対応から順序対応に交換しても可能のまま。各組の距離を $h$ で割った和は同じ対応で実現できる。

片方の要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
