---
title: どんなカードの対応でも指定勝数を保証する、最小の追加札を求める
documentation_of: ../../daily/algorithm/AdversarialCardSupplement.hpp
---

相手の $N$ 枚、自分の $N-1$ 枚、デッキ最大値が与えられる。未使用の一枚を手札に追加し、一対一で比較する。 どの対応に対しても指定勝数以上になる最小の追加札を返す。存在しなければ解なし。

## API

`adversarial_card_supplement(opponent,own,deck,wins)`。実札は1〜deckの相異なる整数、相手の札は1〜100万枚。大きい方が勝つ。

~~~cpp
#include "daily/algorithm/AdversarialCardSupplement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{28,51,29},b{50,52}; assert(adversarial_card_supplement(a,b,52,2)==30);
}
~~~

## 正当性と計算量

相手札を昇順に見て、負かせる最弱の自札（同値も非勝ち）と組ませると非勝ちの最大組数になる。追加札を強くしても保証勝数は減らないため、仮に使用済みの札も許して境界を二分探索し、境界以上の未使用の最小順位を選ぶ。

枚数 $N$、最大順位 $D$ として時間 $O(N\log N+N\log(D+1))$、空間 $O(N)$。
