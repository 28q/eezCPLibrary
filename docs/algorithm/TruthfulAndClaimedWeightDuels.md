---
title: 重さを正直に告げる場合と任意に宣言する場合の最良勝数を並べて求める
documentation_of: ../../daily/algorithm/TruthfulAndClaimedWeightDuels.hpp
---

同枚数で重さが相異なる二組の石がある。先手は一枚を選んで重さを宣言し、後手は宣言より重い最小の石、なければ最軽の石を出す。得点は実際の重さで決まる。 先手が真の重さしか言えない場合と宣言を自由に選べる場合の最大得点を求める。

## API

`weight_duel_scores(first,second)`。重さは相対順のみを使う符号付き64ビット。全ての石の重みは互いに異なること。`truthful,claimed` を返す。

~~~cpp
#include "daily/algorithm/TruthfulAndClaimedWeightDuels.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto s=weight_duel_scores({1,4},{2,3}); assert(s.truthful==1 && s.claimed==1);
}
~~~

## 正当性と計算量

正直戦の後手は、勝てるとき最小の勝ち札を使い、無理なら最軽を捨てる。この行動はどの提示順でも後手の最大勝数を保つ（最適な対応の二札を交換）。宣言自由なら後手の各札を前後の重みの間の宣言で引き出せるため、先手が勝てる対の最大マッチング数が答え。どちらの最大数も昇順で勝てる最小札を割り当てる。

枚数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
