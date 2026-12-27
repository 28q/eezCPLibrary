---
title: 残した各値がその選択順位で割り切れる部分列を数える
documentation_of: ../../daily/algorithm/DivisibleRankSubsequenceCounts.hpp
---

整数列から一部を消し、残った列の第 $j$ 項が $j$ で割り切れるようにする。選ぶ元添字が異なる部分列を、長さ別に数える。

## API

`eez::daily::divisible_rank_subsequence_counts(a,mod)`

添字 $j$ に長さ $j$ の個数を格納。添字零は空部分列一通り（法で剰余）。 各入力値は正の int。法は任意の正の int で、素数でなくてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(\sum_i\min(i+1,\sqrt{A_i}))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DivisibleRankSubsequenceCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=divisible_rank_subsequence_counts({1,2,3},100); assert((v==std::vector<int>{1,3,1,1}));
}
~~~

## 成立する理由

今の値を末尾に置ける長さはその値の約数に限られる。各長さの通り数に、一つ短い通り数を降順に足す。短い接頭辞は順位を直接、小さい値は約数対を列挙して更新する。

**関連問題：** [CF1061C](https://codeforces.com/contest/1061/problem/C)
