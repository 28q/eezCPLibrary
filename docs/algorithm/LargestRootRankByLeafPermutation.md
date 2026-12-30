---
title: 各内部頂点の min/max 演算付き木の葉への順列割当による根値最大化
documentation_of: ../../daily/algorithm/LargestRootRankByLeafPermutation.hpp
---

## 問題

葉に相異なる連続順位を付ける。各内部駅で指示どおり子の値の最小か最大を取り、根の値を最大にする順位割当を求める。

## API

`largest_root_rank_by_leaf_permutation(parent,is_max)`。`is_max[v]` は 1 なら最大、0 なら最小を選ぶ。葉のフラグは無視する。葉に 1 から葉数までの順位を各一回与える。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

根値をある閾値以上にするため、上位順位を何枚の葉に置く必要があるかを計算する。葉は一枚、最大駅は最も安い子一つ、最小駅は全ての子分の合計。必要枚数を $b$、葉数を $L$ とすれば最大値は $L-b+1$。この選択に上位 $b$ 枚を割り当てることで実現する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LargestRootRankByLeafPermutation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=largest_root_rank_by_leaf_permutation({-1,0,0,1,1},{1,0,0,0,0});
    assert(z.first==3 && z.second[2]==3);
}
~~~
{% endraw %}
