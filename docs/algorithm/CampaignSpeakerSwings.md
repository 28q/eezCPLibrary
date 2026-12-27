---
title: 訪問地の支持票を移して新規票も加え、過半差を逆転する最少訪問数を求める
documentation_of: ../../daily/algorithm/CampaignSpeakerSwings.hpp
---

各地域 $i$ は初め相手に $A_i$ 票を与える。訪問するとそれらが自分に移り、さらに自分に $B_i$ 票入る。 自分の得票を相手より厳密に多くする最少訪問数の訪問先を返す。

## API

`campaign_speaker_swings(regions)`。非負32ビット票の組を受け、元の地域番号を効果順に返す。全地域訪問でも同票止まりなら `nullopt`。32ビット件数以下。

~~~cpp
#include "daily/algorithm/CampaignSpeakerSwings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {3,0},{1,1} }; auto p=campaign_speaker_swings(a); assert(p && *p==std::vector<std::size_t>{0});
}
~~~

## 正当性と計算量

訪問前の票差は $-\sum A_i$。1地域の訪問で差は $2A_i+B_i$ 増す。訪問数を固定したときこの増加量の大きい地域を選ぶのが最良なので、降順の和が必要差を初めて超えたところで打ち切る。

地域数 $N$ に対し時間 $O(N\log(N+2))$、空間 $O(N)$。
