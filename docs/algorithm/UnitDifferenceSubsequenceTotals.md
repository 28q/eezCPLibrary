---
title: 隣接値の差が常に1の部分列の個数と要素総和
documentation_of: ../../daily/algorithm/UnitDifferenceSubsequenceTotals.hpp
---

整数列から添字を順序通りに選ぶ。隣り合う選択値の差の絶対値が常に 1 となる非空部分列について、個数と各部分列の要素和の総和を求める。

## API

`eez::daily::unit_difference_subsequence_totals(a)`

count と sum をいずれも $10^9+7$ で割った非負剰余として返す。 同じ値列でも添字が異なれば別に数える。負の入力や単点にも対応。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(D)$ 空間。$D$ は相異数。

## 使用例

~~~cpp
#include "daily/algorithm/UnitDifferenceSubsequenceTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=unit_difference_subsequence_totals({1,2,1}); assert(q.count==6 && q.sum==14);
}
~~~

## 成立する理由

新しい値 $x$ で終わる列は、単点または終端が $x-1,x+1$ の古い列を伸ばすものに限る。後者の旧要素和に、作った全列の個数の $x$ 倍を加える。

**関連問題：** [LC3351](https://leetcode.com/problems/sum-of-good-subsequences/)
