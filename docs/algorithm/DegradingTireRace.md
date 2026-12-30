---
title: 連続処理時間が等比増加し固定費用でリセットできる最短処理時間
documentation_of: ../../daily/algorithm/DegradingTireRace.hpp
---

## 問題

新品での周回時間 $f$ と連続周回ごとの倍率 $r$ が異なるタイヤを何本でも使える。交換時間が一定のとき、規定の周回数を走り切る最短時間を求める。

## API

`degrading_tire_race(tires,change,laps)` は最短時間を符号付き64ビットで返す。各タイヤは `(first,ratio)` でどちらも符号付き32ビット、`first>=1`、`ratio>=2`。タイヤは1種類以上、`change` と `laps` は非負。最初の装着に交換時間はかからない。

## 計算量

許す最長スティントを $L$、種類数を $T$、周回数を $N$ とし、$O((T+N)L)$ 時間、$O(N+L)$ 領域。$L=O(\log(2+C+F))$（$C$ は交換時間、$F$ は最小初周時間）。

## なぜ正しいか

次の1周が「交換して最速の新品で1周」より遅ければ、そのタイヤを使い続ける必要はない。連続何周まで有利かを種類別に列挙し、長さごとの最小連続時間を求める。最終スティントの長さを全て試す DP が、すべての有用な交換列を網羅する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DegradingTireRace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> tires{{2,3},{3,4}};
    assert(degrading_tire_race(tires,5,4)==21);
}
~~~
{% endraw %}
