---
title: 二列の各位置から一方を選んで選択元ごとの和が等しい区間数
documentation_of: ../../daily/algorithm/BalancedTwoRowIntervalSelections.hpp
---

長さの等しい整数列 $A,B$ に対して非空の連続区間を選び、各位置で上列または下列の一方を採用する。上列の採用値の和と下列の採用値の和が等しい選び方を、右端別に数える。

## API

`eez::daily::balanced_two_row_interval_selections(upper,lower)`

出力 [i] は右端 i を含む区間と列選択の組数を $10^9+7$ で割った値。 選んだ寄与が同じでも、どちらの列を選ぶかは区別する。数値幅が大きいと状態数が急増する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(ND\log(D+1))$ 時間、出力以外に $O(D)$ 空間。$D$ は一つの右端に対する異なる和差の最大数。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedTwoRowIntervalSelections.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=balanced_two_row_interval_selections({1,1},{1,1}); assert(q==std::vector<int>({0,2}));
}
~~~

## 成立する理由

上を $+A_i$、下を $-B_i$ として和差を記録する。区間を新しく始める二択と、直前の右端までの区間に一択を追加する二通りを足す。各右端の和差 0 が必要な答え。

**関連問題：** [LC2143](https://leetcode.com/problems/choose-numbers-from-two-arrays-in-range/)
