---
title: 二候補の開票途中で、独立な残票による過半数確率を厳密に求める
documentation_of: ../../daily/algorithm/UncountedBallotMajority.hpp
---

総票数、開票済みの二候補の票数を与える。未開票の各票は公平な独立二択で、同数は勝利に含めない。 勝利票列数と全票列数、勝率が指定百分率を厳密に超えるかを返す。

## API

`uncounted_ballot_majority(total,first,second,percent)`。未開票62票以下、閾値0〜100。返却の3要素は勝利列数・全列数・閾値超過0/1。

~~~cpp
#include "daily/algorithm/UncountedBallotMajority.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=uncounted_ballot_majority(3,1,1,50);assert(z[0]==1 && z[1]==2 && !z[2]);
}
~~~

## 正当性と計算量

未開票 $U$ 枚で第一候補が $k$ 票得るパターン数をPascalの加法で求める。過半数になる項を合計する。百分率との比較は全列数を100で割って積のあふれを防ぐ。

未開票数 $U$ に対して時間 $O(U^2)$、空間 $O(U)$。
