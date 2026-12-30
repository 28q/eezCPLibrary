---
title: 円周上の K 始点から一方向への重み付き距離和最小化
documentation_of: ../../daily/algorithm/CircularEntrancePlacement.hpp
---

## 問題

円周の各部屋に来る人数があり、ちょうどK個の扉を設置する。各客が一方向に歩行して自室に至る総距離を最小化。

## API

`circular_entrance_distance(demand,k)` はちょうど $k$ 個の入口を置き、番号が増す向きに各人を自室まで歩かせる最少距離。需要は `uint32_t`。空円なら `k=0` のみ。他は $1\le k\le N$。範囲外の値が必要なら `overflow_error`。

## 計算量

時間 $O(KN^3)$、補助空間 $O(N)$。$N$ が 100 程度の小規模円環向け。

## なぜ正しいか

最適配置に含まれる入口の一つを円の先頭に固定すると、各入口は次の入口の直前までの連続区間を受け持つ。区間の先頭から各需要までの距離を集計しながら、入口数と処理済み区間長で分割 DP する。全切断位置を試せば最適配置を含む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularEntrancePlacement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,0,2,0};assert(circular_entrance_distance(a,2)==0);
}
~~~
{% endraw %}
