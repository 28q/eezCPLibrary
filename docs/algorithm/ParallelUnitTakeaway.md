---
title: 選んだ複数の山から一個ずつ同時に取るゲームの必勝手を返す
documentation_of: ../../daily/algorithm/ParallelUnitTakeaway.hpp
---

手番では任意の非空個の山を選び、各山から一個ずつ取る。最後の石を取った人の勝ち。 先手が必勝なら、必勝状態を保つため最初に選ぶ山番号を返す。

## API

`parallel_unit_takeaway(piles)` は非負64ビットの列。必敗時（全山空を含む）は `nullopt`。

~~~cpp
#include "daily/algorithm/ParallelUnitTakeaway.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{1,2,3}; auto z=parallel_unit_takeaway(a); assert((z && *z==std::vector<std::size_t>{0,2}));
}
~~~

## 正当性と計算量

全てが偶数なら、任意の合法手で少なくとも一つの奇数山が生まれる。逆に奇数山があれば、それら全てから一個ずつ取って全て偶数にできる。総数が必ず減り、全山空は偶数状態の終局なので帰納法からこの二分類は必要十分。

時間 $O(N)$、返した手に $O(N)$ 空間。
