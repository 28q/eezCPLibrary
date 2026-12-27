---
title: 距離が指定帯域の二点から高さ和と距離の合計を最大化する
documentation_of: ../../daily/algorithm/DistanceBandedPointPairScore.hpp
---

座標順の点 $(x_i,y_i)$ から $i<j$ を選ぶ。点間距離が指定の閉区間内であるという制約のもと、両方の高さと距離の合計を最大化する。

## API

`eez::daily::distance_banded_point_pair_score(points,lo,hi)`

最大値および最適添字対を返す。同点では辞書順最小、不可能なら nullopt。 座標は非減少の int で同座標も可。距離範囲は非負 int64_t、上端以下に下端を置く。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistanceBandedPointPairScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=distance_banded_point_pair_score({ {1,3},{2,0},{5,10},{6,-10} },0,1); assert(p && p->score==4 && p->i==0 && p->j==1);
}
~~~

## 成立する理由

右端 $j$ を固定すると、左端の得点への寄与は $y_i-x_i$。許される左端は座標順の窓なので、追加・期限切れを処理しながら単調 deque で最良値を保てる。

**関連問題：** [LC1499](https://leetcode.com/problems/max-value-of-equation/)
