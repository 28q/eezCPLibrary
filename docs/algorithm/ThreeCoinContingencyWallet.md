---
title: 候補のどの一価格でもちょうど払える、1・2・3円貨の最少枚数を求める
documentation_of: ../../daily/algorithm/ThreeCoinContingencyWallet.hpp
---

価格候補が複数ある。実際に買うのはそのうち一つだけで、財布の硬貨の部分集合を使いお釣りなしで支払う。 どの候補にも対応する、1・2・3円貨の枚数内訳の一つを返す（総枚数最小）。

## API

`three_coin_contingency_wallet(prices)`。各価格は32ビット非負。空なら全て0。

~~~cpp
#include "daily/algorithm/ThreeCoinContingencyWallet.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{4,5,6};auto z=three_coin_contingency_wallet(a);assert(z[0]+z[1]+z[2]==3);
}
~~~

## 正当性と計算量

1円三枚は1円一枚＋2円一枚、2円三枚は1円一枚＋2円一枚＋3円一枚に替えても元の部分和を全て作れる。この置換は1・2円の総枚数を減らす。小額二種を高々二枚ずつ列挙し、価格ごとに必要な最少3円枚数の最大を取る。

時間 $O(N)$、空間 $O(1)$。
