---
title: 最近傍選択点からの距離を最大にする空点の挿入・削除
documentation_of: ../../daily/algorithm/FarthestSeatRoom.hpp
---

1列の N 点から、選択済みのどの点にも属さない位置を追加する。最近傍選択点との距離が最大の点を選び、同距離なら最左を選ぶ。指定点の削除操作も処理する。

## API

`eez::daily::FarthestSeatRoom(n); seat(); leave(i); occupied()`

`seat()` が着席位置を返し、満席なら `nullopt`。`leave(i)` で席を空ける。 全て空なら左端。零席を許す。不正な席・空席からの退出は例外。`occupied()` は昇順の在席位置。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 着席・離席 $O(\log(G+2))$、在席出力 $O(G)$、空間 $O(G+1)$。$G$ は現在の在席数。

## 使用例

~~~cpp
#include "daily/algorithm/FarthestSeatRoom.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FarthestSeatRoom s(10); assert(s.seat()==0 && s.seat()==9 && s.seat()==4 && s.seat()==2); s.leave(4); assert(s.seat()==5);
}
~~~

## 成立する理由

連続空席ごとの最良席は内側なら両端の中点、外側なら列の端。候補を距離の降順、座席の昇順に保持する。着席は一つの空間を二分し、退出はその左右を結合するだけでよい。

**関連問題：** [LC855](https://leetcode.com/problems/exam-room/)
