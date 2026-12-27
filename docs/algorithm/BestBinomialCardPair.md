---
title: 二枚の整数札を二項係数の上段と下段に使い、係数を最大化する
documentation_of: ../../daily/algorithm/BestBinomialCardPair.hpp
---

非負整数札から異なる二枚を選び、$r\le n$ として二項係数 $\binom nr$ を作る。 最大の係数を与える上段・下段の元添字を返す。

## API

`best_binomial_card_pair(cards)` は非負32ビット入力。二枚未満なら `nullopt`。巨大な係数自体は計算しない。

~~~cpp
#include "daily/algorithm/BestBinomialCardPair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{6,9,4,2,11}; auto p=best_binomial_card_pair(a); assert(p && a[p->first]==11 && a[p->second]==6);
}
~~~

## 正当性と計算量

下段 $r$ 固定なら上段は大きいほどよいので最大札を上段にできる。上段固定の二項係数は対称かつ中央まで単調増加するから、残りの札のうち $|2r-n|$ 最小の札を選べばよい。

時間 $O(N)$、空間 $O(1)$。
