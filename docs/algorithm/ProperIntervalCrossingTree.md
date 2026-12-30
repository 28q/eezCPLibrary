---
title: 区間の非包含交差を辺とするグラフの木判定
documentation_of: ../../daily/algorithm/ProperIntervalCrossingTree.hpp
---

## 問題

端点の相異なる区間が与えられる。一方の端点だけが他方の内部にある二区間を結ぶと木になるかを求める。

## API

`is_tree(intervals)` は両端の座標がすべて異なる非空区間列を受け取る。包含・分離の組は辺にしない。

## 計算量

時間 \(O(N\log N)\)、空間 \(O(N)\)。

## なぜ正しいか

左端の昇順に見て、現在の左端より右かつ右端未満で終わる既出区間だけを列挙する。これは交差辺と一対一。連結成分内に辺が出た時点で木ではないので終了し、密な入力でも \(N\) 本を超えて辺を調べない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ProperIntervalCrossingTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(ProperIntervalCrossingTree::is_tree({{0,3},{2,5},{4,6}}));
}
~~~
{% endraw %}
