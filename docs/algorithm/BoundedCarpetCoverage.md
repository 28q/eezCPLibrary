---
title: 長さ L 以下の区間を高々 C 個選ぶ未被覆重み和の最小化
documentation_of: ../../daily/algorithm/BoundedCarpetCoverage.hpp
---

非負重み列に対し、長さ L 以下の区間を高々 C 個選び、どの区間にも含まれない位置の重み和を最小化する。

## API

`eez::daily::minimum_uncovered_carpet_weight(weight,c,l)`

最小の未被覆重み。 重なって置いてよい。$C\ge0,L\ge1$、重み非負。条件違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $C>0$ なら $O(NC)$ 時間・$O(N)$ 空間。$C=0$ は $O(N)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedCarpetCoverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(minimum_uncovered_carpet_weight({3,0,4,1,2},1,3)==3);
}
~~~

## 成立する理由

最後の点を覆わないならその重みを足す。覆うなら、最後を覆う一枚は左に最大限伸ばしてよい。残る接頭辞を一枚少ない敷物で最適化すればよいので、各枚数で左から右へ計算する。

**関連問題：** [LC2209](https://leetcode.com/problems/minimum-white-tiles-after-covering-with-carpets/)
