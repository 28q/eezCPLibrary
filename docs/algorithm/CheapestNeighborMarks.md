---
title: 最安の未処理点と元の隣を印付けして選択順を求める
documentation_of: ../../daily/algorithm/CheapestNeighborMarks.hpp
---

値と元の添字の辞書順が最小の未処理点を選び、そこおよび元の両隣を処理済みにする。この操作を全点が処理済みになるまで繰り返す。

## API

`eez::daily::cheapest_neighbor_marks(a)`

選んだ位置の順序と値の総和。 同値なら左が先。印の付いた位置は縮約せず、隣は元の添字で判断する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CheapestNeighborMarks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=cheapest_neighbor_marks({2,1,3,4,5,2}); assert(x.score==7 && x.picked.size()==3);
}
~~~

## 成立する理由

候補の優先順位は印付けにより変化しない。最初に優先順位順に並べ、その走査時点でまだ印がなければ選ぶと、未処理点から毎回最小を探した場合と同じ選択列になる。

**関連問題：** [LC2593](https://leetcode.com/problems/find-score-of-an-array-after-marking-all-elements/)
