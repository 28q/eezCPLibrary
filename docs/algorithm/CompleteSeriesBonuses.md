---
title: 各組を完答した時だけのボーナスを含めて目標点に届く
documentation_of: ../../daily/algorithm/CompleteSeriesBonuses.hpp
---

各組には同じ配点の問題が複数あり、組の全問題を解くと一度だけ追加点を得る。組をまたいで解いてよい。 目標に到達する最少問数と、組ごとの解答数を返す。

## API

`complete_series_bonuses(series,goal)`。組数22以下、各 `BonusSeries{count,points,bonus}` の count は正、各値は非負32ビット。不可は `nullopt`。

~~~cpp
#include "daily/algorithm/CompleteSeriesBonuses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<BonusSeries>a{ {2,2,10},{3,3,1} }; auto r=complete_series_bonuses(a,11); assert(r && r->problems==2 && r->solved[0]==2);
}
~~~

## 正当性と計算量

全問解く組を列挙する。未完答の中で単価最大の組に、他の未完答の組から解答を一つ移しても得点は減らない。繰り返せばある組が完答になり別の列挙対象に移るか、部分解答の組が高々一つになる。この形には必ず最適解がある。

組数 $G$ に対して時間 $O(G2^G)$、空間 $O(G)$。
