---
title: 最大の山丸ごとと全山から一個ずつの二択で、最後に取った側が負けるゲームを判定する
documentation_of: ../../daily/algorithm/LargestPileOrLayerGame.hpp
---

菓子の山の大きさが与えられる。一手で最大の山一つを除くか、全ての非空の山から一個ずつ取る。最後に取った側が負ける。 双方最善のとき先手が勝つかを返す。

## API

`largest_pile_or_layer_game(piles)`。非負32ビット。手が既にない初期状態では先手勝ちとする。

~~~cpp
#include "daily/algorithm/LargestPileOrLayerGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,3};assert(largest_pile_or_layer_game(a));
}
~~~

## 正当性と計算量

大きい順のフェラーズ図で、一手は先頭行か列の削除。同じ開始マスから斜め右下にマスがあれば勝敗はそこと等しい。斜め先が負けなら隣二つは勝ち。斜め先が勝ちならそこから負けマスへ進めるので、その負けマスを共有する手前側は勝ちとなり、元の位置の隣の一方が負けになる。最後の対角マスでは右腕か下腕が奇数長なら相手へ負け位置を渡せる。

時間 $O(N\log N)$、空間 $O(N)$。
