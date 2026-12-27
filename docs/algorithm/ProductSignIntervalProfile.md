---
title: 積の符号別に区間数と最長区間を求める
documentation_of: ../../daily/algorithm/ProductSignIntervalProfile.hpp
---

符号付き整数列に対して、積が負・零・正となる非空連続区間数と、その符号になる最長区間を求める。

## API

`eez::daily::product_sign_interval_profile(a)`

count と longest は負・零・正の順。longest は半開区間、未出現なら nullopt。 長さ同値なら最左。積そのものは計算しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ProductSignIntervalProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=product_sign_interval_profile({-2,0,3}); assert(q.count[0]==1 && q.count[1]==4 && q.count[2]==1);
}
~~~

## 成立する理由

最後の零以降の負数個数の偶奇を追い、各偶奇の累積出現数と初出位置から個数と最長を得る。最後の零以前を始点とする区間はすべて零積である。

**関連問題：** [LC1567](https://leetcode.com/problems/maximum-length-of-subarray-with-positive-product/)
