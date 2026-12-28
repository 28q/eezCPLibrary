---
title: 各部分木の最多出現ラベルの合計
documentation_of: ../../daily/algorithm/SubtreeMostFrequentLabelSums.hpp
---

## 問題

各頂点が一つの整数ラベルを持つ根付き木に対して、各部分木で最頻度の異なるラベルをすべて足す。

## API

`sums(parent,label)` は符号付き32ビットのラベルを受け取り、64ビットの和を返す。各ラベルは同率なら一回だけ加える。

## 計算量

時間 \(O(N\log^2 N)\)、空間 \(O(N)\)。

## なぜ正しいか

各部分木でラベル別の正確な出現数と最多頻度を持つ。小さい子の袋を大きい袋に併合する際、増えたラベルだけで最多と同率和を更新できる。袋の大小は総頂点数で選ぶため、移された要素を含む袋は一回ごとに倍以上になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SubtreeMostFrequentLabelSums.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=SubtreeMostFrequentLabelSums::sums({-1,0,0,0},{3,2,3,2});
    assert(z[0]==5);
}
~~~
{% endraw %}
