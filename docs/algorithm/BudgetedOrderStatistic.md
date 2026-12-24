---
title: 単位加算で指定順位の値を最大化する
documentation_of: ../../daily/algorithm/BudgetedOrderStatistic.hpp
---

任意の要素に合計 $B$ 以下の単位加算を適用する。順位は昇順・0 始まりで与える。 操作後の指定順位の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_incremented_rank(values,rank,budget)`。順位が範囲外なら `nullopt`。予算は 32 bit、答えは 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BudgetedOrderStatistic.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_incremented_rank(A{1,2,3,4},2,5)==6);
}
~~~

## 正当性と計算量

目標値 $h$ に順位値を上げるには、少なくとも上位 $N-r$ 個を $h$ 以上にする必要がある。最も大きい元値を選ぶのが最安。従って整列後の $r$ 番以降で最も低い同値群を水位のように上げ、最後の予算を現在の群の人数で割ればよい。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
