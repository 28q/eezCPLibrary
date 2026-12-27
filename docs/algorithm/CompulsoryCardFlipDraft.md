---
title: 一枚反転してから他方が任意の一枚を得る公開カードゲームの最適得点を求める
documentation_of: ../../daily/algorithm/CompulsoryCardFlipDraft.hpp
---

各カードは両面に整数を持ち、すべて指定の面から始まる。最小化側が残る一枚を必ず裏返し、最大化側が任意の一枚を取り、現在の表の整数を得る。全カードで繰り返す。 双方最善での最大化側の合計得点を返す。

## API

`compulsory_card_flip_draft(cards)`。各対は初期表と裏の符号付き32ビット整数、100万枚以下。負値・同値を許し、空なら0。

~~~cpp
#include "daily/algorithm/CompulsoryCardFlipDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>>a{ {6,4},{2,1},{5,3} }; assert(compulsory_card_flip_draft(a)==12);
}
~~~

## 正当性と計算量

各カードで得たい側を良、反対を悪とする。初期の表の良面枚数が偶数なら、反転直後は奇数なので最大化側が良面を一枚取って偶数に戻し、全て良面で取れる。初期奇数なら最小化側が良面を毎回一枚反転し、全て良面で取り切ることを防げる。一方、面差最小の一枚だけ所望面を逆にすれば偶数戦略を使えるため、損は最小面差ちょうど。同値カードはどちらを良としても損0。

時間 $O(N)$、空間 $O(1)$。
