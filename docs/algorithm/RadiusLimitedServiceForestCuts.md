---
title: どの駅も指定距離以内で窓口に届くように最多の路線を外す
documentation_of: ../../daily/algorithm/RadiusLimitedServiceForestCuts.hpp
---

## 問題

木、サービス窓口がある駅、距離上限が与えられる。全駅が残した路線だけでいずれかの窓口へ上限以内に到達可能という条件のもと、最大数の辺を取り除く。

## API

`cuts(parent, stations, radius)`。`stations` には重複可。可なら「頂点 $v$ と親を結ぶ辺を消す」という $v$ の列を返す。そもそも距離内に窓口のない駅があれば `nullopt`。

## 計算量

駅数 $N$、窓口入力件数 $K$ に対し時間・空間 $O(N+K)$。

## なぜ正しいか

全窓口を同時に始点にして木を BFS し、各駅に最短距離と担当窓口を付ける。同じ担当の駅は、その窓口へ続く BFS 辺で必ず連結。異なる担当間の辺だけを消すと、一窓口につき一成分となり距離も保たれる。窓口のない成分は作れないため、これ以上多くの辺は消せない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RadiusLimitedServiceForestCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>p{-1,0,1,2},s{0,3};auto a=RadiusLimitedServiceForestCuts::cuts(p,s,1);
    assert(a && a->size()==1);
}
~~~
{% endraw %}
