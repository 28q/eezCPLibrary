---
title: 区間の先頭で符号をリセットして交代和を最大化する
documentation_of: ../../daily/algorithm/AlternatingSegmentRestarts.hpp
---

整数列を連続区間に分割し、各区間の先頭を正符号として以後交互に加減算する。全区間の得点和の最大値を求める。

## API

`eez::daily::alternating_segment_restarts(a)`

最大得点。空列は0。 任意の境界で新しい区間を始められる。元列を並べ替えない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingSegmentRestarts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_segment_restarts({1,-2,3,4})==10);
}
~~~

## 成立する理由

各新しい点は区間を切って常に正にできる。負にできるのは直前が正の場合だけ。この二状態の最良値があれば十分で、直前までの最大得点と正で終わる最大得点を持てば更新できる。

**関連問題：** [LC3196](https://leetcode.com/problems/maximize-total-cost-of-alternating-subarrays/)
