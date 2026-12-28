---
title: 三段階の札を一対一に対戦させ、符号付き得点を最大化する
documentation_of: ../../daily/algorithm/TernaryContestPairScore.hpp
---

双方に0,1,2の札が与えられる。札 $x,y$ の対戦で $x>y$ なら $xy$ 点、同値なら0点、それ以外は $-xy$ 点を得る。 一対一の全組合せのうち最大の合計点を返す。

## API

`ternary_contest_pair_score(first,second)`。配列は各値の枚数（非負32ビット）。総枚数が異なれば例外。

~~~cpp
#include "daily/algorithm/TernaryContestPairScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::uint32_t,3>a{0,2,1},b{1,1,1};assert(ternary_contest_pair_score(a,b)==0);
}
~~~

## 正当性と計算量

正得点は(2,1)、負得点は(1,2)だけで、絶対値は2。2対1を可能な限り作っても交換で損をしない。次いで相手の残りの2を自分の0または余った2で中和し、余った分だけが負となる。

時間・空間 $O(1)$。
