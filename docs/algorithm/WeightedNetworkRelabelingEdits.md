---
title: 頂点の置換と重み付き辺編集によるグラフ一致の最小費用
documentation_of: ../../daily/algorithm/WeightedNetworkRelabelingEdits.hpp
---

## 問題

二つの単純無向網を与える。第二の網の頂点対別の価格を払って辺の有無を変え、番号を付け直して第一の網に一致させる最少費用を求める。

## API

`solve(target, editable, cost)`。3 枚の対称な正方表を指定（0/1 隣接、費用は非負）。`mapping[i]` は target の駅 i に対応する editable の駅。$N\le 10$。

## 計算量

時間 $O(N!N^2)$、空間 $O(N^2)$（出力を含む）。

## なぜ正しいか

対応を固定すると、隣接が異なる頂点対だけを一度ずつ反転するのが最適。全単射のうち最も安いものを選び、不一致対をもう一度列挙して証拠を返す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedNetworkRelabelingEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using W=WeightedNetworkRelabelingEdits;
    auto r=W::solve({{0,1},{1,0}},{{0,0},{0,0}},{{0,7},{7,0}});
    assert(r.cost==7 && r.edits.size()==1);
}
~~~
{% endraw %}
