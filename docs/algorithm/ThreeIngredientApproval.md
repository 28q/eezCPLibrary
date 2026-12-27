---
title: 三成分の総量を固定し、すべての最低配合量を満たす注文数を最大化する
documentation_of: ../../daily/algorithm/ThreeIngredientApproval.hpp
---

総量 $B$ の整数単位を三成分に配分する。客ごとに三成分それぞれの最低必要量があり、三つとも満たすと承認する。 最大承認人数と最適な配合を一つ返す。

## API

`three_ingredient_approval(budget,minimums)`。各量は32ビット非負整数。不可能な注文は無視し、空なら任意配合。

~~~cpp
#include "daily/algorithm/ThreeIngredientApproval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> a{ {2,1,0},{1,1,1},{0,3,1} }; auto z=three_ingredient_approval(4,a); assert(z.accepted==2);
}
~~~

## 正当性と計算量

第一成分は、満たす客の第一要求の最大値まで下げ、余りを第三に回してよい。第一成分 $a$ を固定すると、客 $i$ の第二成分の許容範囲は整数区間 $[b_i,B-a-c_i]$。第三は残りで決まる。区間端を走査して重なりの最大値を取る。

客数 $N$、第一要求の異なる件数 $A$ に対し時間 $O((A+1)N\log N)$、空間 $O(N)$。
