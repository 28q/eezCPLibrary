---
title: 選んだ二つの K 部分列をソートして成分ごとに厳密比較する選択数
documentation_of: ../../daily/algorithm/RankedTeamBuildingCount.hpp
---

二つの名簿からそれぞれ $K$ 人を選び、選ばれた人を強さ順で対応させる。全順位で一つ目の名簿の人が厳密に強くなければならない。 添字部分集合の組として異なる選び方を指定法で数える。

## API

`ranked_team_building_count(a,b,k,mod=1000000009)`。強さは符号付き32ビット、法は正32ビット。同点は元添字で一意に並べる。同じ二組の選抜に異なる全単射を複数数えない。

~~~cpp
#include "daily/algorithm/RankedTeamBuildingCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{2,4,6},b{1,3}; assert(ranked_team_building_count(a,b,2)==3);
}
~~~

## 正当性と計算量

両名簿を昇順にする。長さ $i,j$ の接頭辞から $t$ 人ずつ選ぶとき、末尾の少なくとも片方を使わない解を包除で足す。両末尾を使う場合は二人が共に選抜の最後であり、厳密に勝てるときだけ一つずつ短い接頭辞の $t-1$ 人の解を足す。

時間 $O(N\log(N+2)+M\log(M+2)+KNM)$、空間 $O(NM+N+M)$。
