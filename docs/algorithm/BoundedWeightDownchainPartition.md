---
title: 頂点数・重み和に上限がある根付き木の下向きパス分解
documentation_of: ../../daily/algorithm/BoundedWeightDownchainPartition.hpp
---

## 問題

正の荷重を持つ根付き木を、頂点数・荷重和に上限がある下降路へ分割する。必要な下降路の最小本数と分割を求める。

## API

`bounded_weight_downchain_partition(parent, weights, length_limit, sum_limit)`。重みは正の `uint32_t`、頂点数上限は正。各路を上から順に返す。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

各末端から許容される最浅深さを祖先上の累積和で求める。部分木を下から処理し、子に残った鎖のうち接続可能で最も浅くまで伸びるものを一つ継ぐ。継がず新しい鎖を始める選択は、上でその新しい鎖を切れば現在の節約 1 本で相殺できる。継ぐ選択どうしでは最浅まで達するものが将来の接続をすべて包含する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedWeightDownchainPartition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto x=bounded_weight_downchain_partition({-1,0,1},{2,2,2},3,4);
    assert(x && x->size()==2);
}
~~~
{% endraw %}
