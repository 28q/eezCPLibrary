---
title: 行最小かつ列最大のセルがない順列盤を数える
documentation_of: ../../daily/algorithm/SaddleFreeGridPermutations.hpp
---

1から HW の相異なる整数を長方形に並べる。各セルが「同じ行にもっと小さい値がある」「同じ列にもっと大きい値がある」の少なくとも一方を満たす配置数を求める。

## API

`saddle_free_grid_permutations(h,w)`。正の縦横で100万マス以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SaddleFreeGridPermutations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(saddle_free_grid_permutations(2,2)==8);
}
~~~
{% endraw %}

## 正当性

違反セルは行最小かつ列最大で、二個あれば、一方の行と他方の列の交点で順序矛盾する。特定セルが違反するには、同行・同列の H+W−1 個の相対順位で、列の残りが全てそれより小さく、行の残りが全て大きい必要十分である。各場所の件数を足して全配置から引く。

## 計算量・制約

時間 $O(HW+\log p)$、空間 $O(HW)$。$p=998244353$。
