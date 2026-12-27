---
title: リードスートと切り札の優先順位で各トリックの勝者を求める
documentation_of: ../../daily/algorithm/LeadTrumpTrickWinner.hpp
---

一巡のカードを出された順に並べる。切り札があれば切り札、なければ先頭のスートが勝候補で、その中の最高ランクが勝つ。同ランクは先出し優先。 勝者のカード添字を返す。切り札なしのゲームにも対応。

## API

`lead_trump_trick_winner(cards,trump)`。各カードは非負32ビットのスートと符号付き32ビットのランク。空手札は解なし。手持ちからのフォロー義務判定は行わない。

~~~cpp
#include "daily/algorithm/LeadTrumpTrickWinner.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::int32_t>> cards{ {1,9},{2,12},{3,2} }; assert(lead_trump_trick_winner(cards)==0 && lead_trump_trick_winner(cards,3)==2);
}
~~~

## 正当性と計算量

候補順序を、切り札・リードスート・その他の三階級、その中のランクの順と考える。先頭カードが必ずリードスートなので、その他が勝つことはない。現在の勝者より厳密に強いときだけ更新すれば先出し同点規則も保たれる。

一巡の枚数 $N$ に対し時間 $O(N)$、空間 $O(1)$。
