---
title: 各集合が他の選択集合に含まれる非負重み部分集合の最大和
documentation_of: ../../daily/algorithm/DominatedSkillRoster.hpp
---

各人に64種類以内の技能集合と非負得点がある。本人以外の班員がその技能をすべて持つことを全員に要求する。 条件を満たす全ての班に含まれ得る人の添字と、その全員を採用した最大得点を返す。

## API

`dominated_skill_roster(people)`。各人は(技能マスク,非負32ビット得点)。$N\le10^6$。空班の点は0。

~~~cpp
#include "daily/algorithm/DominatedSkillRoster.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint64_t,std::uint32_t>>a{ {3,4},{3,5},{2,1},{8,10} };assert(dominated_skill_roster(a).first==10);
}
~~~

## 正当性と計算量

包含先をたどると、有限集合なので最終的に二人以上に共通する同一マスクへ着く。逆にこのようなマスクの部分集合なら、重複マスクの二人を含む班に全員入れられる。得点非負ゆえ全採用でよい。

異なる重複マスク数 $D$ に対して時間 $O(N(\log N+D))$、空間 $O(N)$。
