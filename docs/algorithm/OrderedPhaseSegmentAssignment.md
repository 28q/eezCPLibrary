---
title: 順序固定の状態別得点列を非空区間に分割する最大和
documentation_of: ../../daily/algorithm/OrderedPhaseSegmentAssignment.hpp
---

状態ごとの時刻別重み列が与えられる。全位置を状態の順に非空連続区間へ割り当て、各位置の割当先状態の重み和を最大化する。

## API

`eez::daily::ordered_phase_segment_assignment(scores)`

score と各局面の半開終端 ends。位置より局面が多ければ nullopt。 各行が一局面で幅は共通。得点は負も可。空の得点表は空割当。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 局面数 $K$・列長 $N$ に対し $O(KN)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedPhaseSegmentAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ordered_phase_segment_assignment({ {4,0,0},{0,3,7} }); assert(q && q->score==14 && q->ends.front()==1);
}
~~~

## 成立する理由

位置 i を局面 j に入れる場合、前の位置は同じ局面かその一つ前だけ。二者のよい方に得点を足し、局面を開始した遷移を記録すれば全ての切れ目を復元できる。

**関連問題：** [ABC438D](https://atcoder.jp/contests/abc438/tasks/abc438_d)
