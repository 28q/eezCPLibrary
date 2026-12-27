---
title: 一山を1減らした後に同じ高さがあると敗北するゲームの勝者を判定する
documentation_of: ../../daily/algorithm/DistinctPileDecrementGame.hpp
---

公開された非負整数の山で、交互に正の山一つから1個取る。取れないか、取った直後に同じ高さの二山があれば手番側の負け。 最適に進めたときに先手が勝つかを返す。

## API

`distinct_pile_decrement_first_wins(piles)`。空の山も同じ高さ0として扱い、初期状態の重複も許す。

~~~cpp
#include "daily/algorithm/DistinctPileDecrementGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{2,3,0}; assert(!distinct_pile_decrement_first_wins(a));
}
~~~

## 正当性と計算量

初期の重複は一回で解消しなければならない。重複が一組だけで、その値は正かつ直前の値が存在しないことが必要十分。相異なった後は最終状態が $0,1,\ldots,N-1$ に限られ、一手で総和が1ずつ減る。強制的な初手も含め総和と最終総和の差が奇数なら先手勝ち。

時間 $O(N\log N)$、空間 $O(N)$。
