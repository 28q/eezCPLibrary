---
title: 二倍以内の二値から排他的論理和が最大の組を選ぶ
documentation_of: ../../daily/algorithm/RatioBoundedPairXor.hpp
---

非負32ビット列から $\max(x,y)\le2\min(x,y)$ を満たす二項を選び、その XOR の最大値と添字を求める。

## API

`eez::daily::ratio_bounded_pair_xor(a)`

非空なら value と元の添字 first,second。空列は nullopt。 同じ添字を二度選んでよい。暗黙の補数・負値は扱わない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+WN)$ 時間、$O(WN)$ 空間（$W=32$）。

## 使用例

~~~cpp
#include "daily/algorithm/RatioBoundedPairXor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(ratio_bounded_pair_xor({1,2,3,4,5})->value==7);
}
~~~

## 成立する理由

値順に右端を走査し、現在の半分未満を窓から取り除く。残る値はすべて条件を満たす。個数付き二分トライで上位から異なるビットを優先すると XOR が最大になる。

**関連問題：** [LC2935](https://leetcode.com/problems/maximum-strong-pair-xor-ii/)
