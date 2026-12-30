---
title: 各位置の2候補から選び隣接値が異なる列の個数
documentation_of: ../../daily/algorithm/NeighborDistinctFaceChoices.hpp
---

各位置に整数の候補が二つずつある。位置ごとに片方を選び、すべての隣接項が異なる選び方を数える。二候補が同値でも選択を区別する。

## API

`eez::daily::neighbor_distinct_face_choices(cards,mod=998244353)`

表裏の向きで区別した総数を指定法で返す。 両面が同じ値でも向きは別とする。空の並びは 1 通り。$M>0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborDistinctFaceChoices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(neighbor_distinct_face_choices({ {1,2},{4,2},{3,4} })==4);
}
~~~

## 成立する理由

末尾の面を固定した二状態を保つ。前の表示値と異なる場合に限りその状態数を足すと、すべての向き列をちょうど一度ずつ数える。

**関連問題：** [ABC291D](https://atcoder.jp/contests/abc291/tasks/abc291_d)
