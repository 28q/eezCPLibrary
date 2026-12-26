---
title: 表または裏の印が等しいカード二枚を交互に取り除く
documentation_of: ../../daily/algorithm/MatchingFacePairGame.hpp
---

各札には二つの印がある。手番プレイヤーは第一の印同士または第二の印同士が等しい二枚を一緒に除く。動けない側が負ける。 先手勝敗と、勝てるときの初手を返す。

## API

`matching_face_pair_game(cards)`。最大22枚。各印は符号付き32ビット。返値 `first_wins, opening` は勝敗と元添字対。

~~~cpp
#include "daily/algorithm/MatchingFacePairGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> c{ {2,0},{2,1},{5,9} }; auto r=matching_face_pair_game(c); assert(r.first_wins && r.opening->first==0);
}
~~~

## 正当性と計算量

残るカードの集合だけで合法手と以後の状態が決まる。小さい集合から順に、合法な二枚を除いた先に負け状態が一つでもあれば勝ち、なければ負けとする。勝ちの場合はその二枚が証拠になる。

時間 $O(N^2 2^N)$、空間 $O(2^N+N)$。
