---
title: 反復可能な減算と一回限りの減算による最少操作数
documentation_of: ../../daily/algorithm/ReusableAndThrownTools.hpp
---

各道具は何回でも振れて、投げると一度だけ大きなダメージを与え失われる。HP を 0 以下にする。 必要な最少攻撃数を求める。

## API

名前空間は `eez::daily`。`minimum_swing_throw_attacks(swing,throw_damage,hp)`。2 配列は同じ長さ、HP は 64 bit。不可能なら `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ReusableAndThrownTools.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_swing_throw_attacks(A{3,5},A{8,10},23)==3);
}
~~~

## 正当性と計算量

最強の通常打撃を $s$ と置く。$s$ 以下の投擲は打撃より有利にならない。より強い投擲は強い順に使い、残りを通常打撃で埋めれば、各手数で達成できる総ダメージが最大。最強打撃の道具を投げる場合は、その投擲を打撃の後に実行すればよい。

道具数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
