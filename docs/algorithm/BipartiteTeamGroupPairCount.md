---
title: グループの二つを選んだ誘導部分グラフの二部性を満たす組数
documentation_of: ../../daily/algorithm/BipartiteTeamGroupPairCount.hpp
---

## 問題

所属組と同時配属を禁止する辺に対し、二組が合同で全員を衝突のない二班に分けられる非順序組対を数える。

## API

`bipartite_team_group_pair_count(groups, group, conflicts)`。組番号は $[0,G)$。空組も選べる。自己衝突がある頂点の所属組は選べない。

## 計算量

頂点数 $N$、禁止辺数 $M$、組数 $G$ に対し、時間 $O(N+G+M\log M)$、空間 $O(N+M+G)$。

## なぜ正しいか

組内部を先に二色に分け、単独でも矛盾する組を除く。単色組内の各連結成分で残る自由度は二班名を交換するかだけ。異なる二組間の禁止辺は、その両成分の交換フラグ間の等号または不等号になる。組対ごとにこの小グラフを二色伝播し、矛盾した組対のみ差し引く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BipartiteTeamGroupPairCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(bipartite_team_group_pair_count(3,{0,0,1},{{0,1},{1,2},{0,2}})==2);
}
~~~
{% endraw %}
