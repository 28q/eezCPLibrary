---
title: 必要面積以上の部屋のうち、希望する番号に最も近い部屋番号を返す
documentation_of: ../../daily/algorithm/NearestEligibleRoomId.hpp
---

各部屋には相異なる整数番号と面積がある。各質問で希望番号と必要面積が与えられる。番号の距離が同じときは小さい番号を選ぶ。 質問ごとに条件を満たす最近番号または該当なしかを返す。

## API

`nearest_eligible_room_ids(rooms,queries)`。組はともに `{int32 番号,uint32 面積}`。返値は元の質問順の `optional<int32_t>`。

~~~cpp
#include "daily/algorithm/NearestEligibleRoomId.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::uint32_t>> q{ {3,2},{2,9} }; auto v=nearest_eligible_room_ids({ {1,3},{5,4} },q); assert(v[0]==1 && !v[1]);
}
~~~

## 正当性と計算量

面積・必要面積の大きい順に部屋と質問を処理して適格な部屋の番号集合を保つ。希望番号の挿入位置の直前と直後だけが最近になりうる。距離比較を64ビットで行い同距離は小さい側にする。

部屋 $N$、質問 $Q$ に対して時間 $O((N+Q)\log(N+Q+2))$、空間 $O(N+Q)$。
