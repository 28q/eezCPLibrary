---
title: 累積和を3の倍数にした人が負ける石取りで先手が勝てるか判定する
documentation_of: ../../daily/algorithm/ResidueThreeStoneDuel.hpp
---

二人が交互に袋から一個ずつ石を取る。今まで取った値の合計が3の倍数になれば、その手番の人が即座に負ける。袋が空になり誰も即敗北しなければ後手勝ち。 双方が最善を尽くした場合に先手が勝つかを返す。

## API

`residue_three_stone_duel(stones)`。非負32ビット石価値。空袋では後手勝ち。

~~~cpp
#include "daily/algorithm/ResidueThreeStoneDuel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,1}; assert(residue_three_stone_duel(a));
}
~~~

## 正当性と計算量

先手は最初に余り1か2を選ぶ。初手1なら、その後の安全な非零列は（追加の1から始まる）1,2,1,2,…に強制される。0札は非零和を変えず安全なので、強制列のどこに挟んでも安全手の合計と手番の偶奇しか変わらない。使える非零札と全0札を使った後も石が残れば、次手が負ける。枯渇なら後手勝ち。初手2も交換して同様に調べる。

石数 $N$ で時間 $O(N)$、空間 $O(1)$。
