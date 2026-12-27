---
title: 大会の重み付き順位点の上位所定件だけを数えてシーズン順位を付ける
documentation_of: ../../daily/algorithm/BestEventSeasonRankings.hpp
---

順位ごとの基礎点、各大会の重みと入賞者名が与えられる。各選手が得た重み付き順位点のうち上位 $M$ 件のみを集計する。 全入賞者の合計得点と順位を返す。同点は同順位、同点内は名前順。

## API

`best_event_season_rankings(points,events,m)`。各大会の入賞人数は基礎点の項数と同じで、同一大会での重複名は不可。基礎点と重みは非負32ビット、合計64ビット超過は例外。名前順は通常の `std::string` の順。

~~~cpp
#include "daily/algorithm/BestEventSeasonRankings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{4,1}; std::vector<SeasonRankingEvent> e{ {2,{"B","A"}},{1,{"A","B"}} }; auto z=best_event_season_rankings(p,e,1); assert(z[0].name=="B" && z[0].score==8 && z[1].rank==2);
}
~~~

## 正当性と計算量

各記録の得点は順位点と大会の重みの積。選手ごとに得点を降順に並べた最初の $M$ 件が最適な採用集合である。合計の降順に全員を並べ、同点群の先頭の1始まり位置を全員の順位とする。

記録総数 $S$、選手数 $A$ に対し、名前比較を一回と数えて時間 $O(S\log S+A\log A)$、空間 $O(S+A)$。
