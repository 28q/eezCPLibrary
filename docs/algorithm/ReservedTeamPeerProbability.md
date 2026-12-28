---
title: 一人を確保したチームに同じ所属の仲間が入る確率を求める
documentation_of: ../../daily/algorithm/ReservedTeamPeerProbability.hpp
---

指定の一人を確定し、残りは全員から一様に非復元抽出する。所属先別の人数と選抜人数を与える。 同所属の他の人を少なくとも一人選ぶ確率を返す。チームが組めなければ解なし。

## API

`reserved_team_peer_probability(groups,home,team)`。所属数100万以下、抽選数と同所属残数の小さい方100万以下。

~~~cpp
#include "daily/algorithm/ReservedTeamPeerProbability.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>g{2,2};auto z=reserved_team_peer_probability(g,0,2);assert(z && *z>0.3333L && *z<0.3334L);
}
~~~

## 正当性と計算量

補集合は残りの同所属者を一人も引かない事象。全残人数 $T$、同所属残人数 $H$、残席 $K$ に対し確率は $\binom{T-H}{K}/\binom{T}{K}$。$H$ と $K$ を交換しても同じなので短い側の積を対数で計算する。

所属数 $M$ で時間 $O(M+\min(H,K))$、空間 $O(1)$。long doubleによる数値計算。
