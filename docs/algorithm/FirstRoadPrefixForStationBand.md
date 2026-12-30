---
title: 辺の順次追加で番号区間の全頂点が連結する最早時刻
documentation_of: ../../daily/algorithm/FirstRoadPrefixForStationBand.hpp
---

## 問題

無向道路が入力順に開通する。各連続駅番号区間について、区間内の全駅が初めて同じ成分に入るまでの開通本数を答える。

## API

`FirstRoadPrefixForStationBand(n, roads)` を構築し、`first(l, r)` で **両端を含む** 0 始まりの駅番号区間を指定する。一駅なら 0、最後まで未連結なら `nullopt`。経路には区間外の駅も利用できる。

## 計算量

構築時間 $O(M\alpha(N)+N\log N)$、構築時空間 $O(N\log N)$、保存空間 $O(N)$、照会 $O(\log N)$。

## なぜ正しいか

区間全体が同じ成分にあることと、区間内のすべての隣接番号対が同じ成分にあることは同値。各隣接対の初回連結時刻を合流履歴から計算する。その区間最大が最も遅い必要開通番号になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstRoadPrefixForStationBand.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,2},{1,2}};
    FirstRoadPrefixForStationBand line(4,e);
    assert(line.first(0,2)==2 && !line.first(1,3));
}
~~~
{% endraw %}
