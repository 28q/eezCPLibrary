---
title: 固定幅区間で覆う点の重みを最大化する
documentation_of: ../../daily/algorithm/WeightedFixedSpanCoverage.hpp
---

整数座標上の点と非負の重みが与えられる。幅 $W$ の閉区間を高々 $K$ 本置いて覆える重みの最大値と配置を求める。

## API

`eez::daily::weighted_fixed_span_coverage(points,width,budget)`

weight は最大値、starts は閉区間の左端。重なっても点は一度だけ数える。 同じ座標にある複数の点はまとめる。$W,K\ge0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる座標数 $D$、$k=\min(K,D)$ として $O(N\log N+kD)$ 時間、$O(N+kD)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedFixedSpanCoverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=weighted_fixed_span_coverage({ {1,2},{3,3},{7,4} },2,1); assert(q.weight==5 && q.starts.front()==1);
}
~~~

## 成立する理由

未処理で最左の点は不採用にするか、そこから右に延びる区間で覆えばよい。非負のため左へ戻す必要はない。次に覆われない点へ飛ぶDPを本数別に行い、採用フラグを復元する。

**関連問題：** [LC2555](https://leetcode.com/problems/maximize-win-from-two-segments/)
