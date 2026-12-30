---
title: P の倍数を高々 K 項含む相異なる連続部分列の個数
documentation_of: ../../daily/algorithm/DistinctDivisibilityBudgetWindows.hpp
---

整数列、正の除数 $P$ と個数上限 $K$ に対し、$P$ の倍数を高々 $K$ 個含む非空連続部分列を値列の重複を除いて数える。

## API

`eez::daily::distinct_divisibility_budget_windows(a,k,p)`

位置列ではなく、等しい整数の並びを1種類とした個数。 負の入力値・0を許す。$P>0, K\ge0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N+B\log(B+1))$ 空間（$B=\lceil N/64\rceil$ は接尾辞索引のブロック数）。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctDivisibilityBudgetWindows.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(distinct_divisibility_budget_windows({2,3,3,2,2},2,2)==11);
}
~~~

## 成立する理由

各始点の許容最大幅を二点法で得る。接尾辞辞書順で、直前の接尾辞との LCP 以下の長さは既出である。倍数制限は値列のみに依存するため、既出語の許容性も一致する。

**関連問題：** [LC2261](https://leetcode.com/problems/k-divisible-elements-subarrays/)
