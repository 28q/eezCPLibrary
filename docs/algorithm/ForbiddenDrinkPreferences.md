---
title: 禁止レシピを避けて全員の二択希望との不一致総数が最小の飲料を作る
documentation_of: ../../daily/algorithm/ForbiddenDrinkPreferences.hpp
---

長さ $P$ の二択レシピについて、各客の希望ビット列と販売不可の完全なレシピを与える。客の希望と異なる座標ごとに不満が1増える。 禁止されていない最小不満のレシピと不満総数を返す。同値なら辞書順最小。全候補禁止なら解なし。

カタログでは同じ契約を二度数えず、[禁止候補を避けて不満総数が最小の二進語を作る](../string/WordRepetitionAndSelection.hpp.html#text-unlisted-binary-preference-optimum) に統合している。このページと既存APIは今まで通り利用できる。

## API

`forbidden_drink_preferences(width,wishes,forbidden)`。明示したビット語のみ、長さ1000まで・禁止語の総長200万まで。

~~~cpp
#include "daily/algorithm/ForbiddenDrinkPreferences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> w{"00","00","11"}, f{"00"}; auto z=forbidden_drink_preferences(2,w,f); assert(z && z->complaints==3 && z->recipe=="01");
}
~~~

## 正当性と計算量

各座標の不満は独立。禁止語のトライ木を作ると、存在しない枝を選んだ後は多数決で残りを最適化できる。存在する枝だけ逆順DPで比較し、禁止された葉の費用は無限大とする。0優先の同値処理で辞書順最小の証人が得られる。

客数 $N$、禁止語数 $F$、長さ $P$ で時間 $O((N+F)(P+1)+P)$、空間 $O(FP+P+1)$。
