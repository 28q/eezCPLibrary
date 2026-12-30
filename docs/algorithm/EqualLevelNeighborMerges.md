---
title: 隣接する (x,x)→x+1 の縮約による列変換
documentation_of: ../../daily/algorithm/EqualLevelNeighborMerges.hpp
---

隣接する x, x を一要素 x+1 に置き換えて指定した列に一致できるかを求める。 元の区間を使う併合証明。回数は N−M。

## API

`eez::daily::equal_level_neighbor_merges(p,q,max_states)`

各手は元の [left,split), [split,right) を result に併合する。既定予算は 16,000,000 セル。予算超過は `std::length_error` であり、到達不能の `std::nullopt` と区別する。負のレベルも可。

**計算量：** 記録した (左端,値) の個数を $S$ として $O(N+M+S)$ 時間、$O(N+S)$ 空間。$S$ の粗い上界は $O(N^2)$。

## 使用例

~~~cpp
#include "daily/algorithm/EqualLevelNeighborMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,2,4}, q{3,4};
    auto a=equal_level_neighbor_merges(p,q);
    assert(a && a->size()==2 && a->back().result==3);
}
~~~

## 成立する理由

値 $h$ に重み $2^h$ を割り当てると併合は重みを保存する。正の重みを足すので、固定した左端と結果の値に対し右端は高々一つ（重みの数値計算は不要）。左端 $i$ のレベル $P_i$ は単一要素。$h+1$ は、$i$ から $h$ を作った直後にもう一つ $h$ を続けられるときだけ作れる。右から表を作り、目標を先頭から一意に切り分け、再帰を使わず併合を復元する。

**関連問題：** [USACO 262144](https://usaco.org/index.php?page=viewproblem2&cpid=648) と同じ局所操作。元問題は任意の連続部分から最大レベルを作る別の目的。
