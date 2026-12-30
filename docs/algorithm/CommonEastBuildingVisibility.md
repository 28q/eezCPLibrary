---
title: 2位置より右側で両方の可視条件を満たす添字数
documentation_of: ../../daily/algorithm/CommonEastBuildingVisibility.hpp
---

高さ列に対し、建物は自分との間にそれより高い建物がなければ見える。二点 $l<r$ の指定ごとに、$r$ より右で両方から見える建物数を求める。

## API

`eez::daily::CommonEastBuildingVisibility(heights)`

count(l,r) は 0 始まりの観測点を使う。 等高の建物は遮らない。観測点自身の高さは視界を遮らない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$ 時間・空間、問合せ $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CommonEastBuildingVisibility.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    CommonEastBuildingVisibility q({9,2,5,1,5}); assert(q.count(0,1)==2);
}
~~~

## 成立する理由

左の点から見えて右の点より東にあるものは、右の点からも見える。左点の直後から、次の『高さが自分以上』の建物を辿る鎖が全可視点。倍加表で右観測点以前を飛ばし、残る鎖の長さを返す。

**関連問題：** [ABC379F](https://atcoder.jp/contests/abc379/tasks/abc379_f)
