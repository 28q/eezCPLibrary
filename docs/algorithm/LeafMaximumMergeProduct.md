---
title: 葉の順番を保って子孫最大値の積による木の合計を最小化
documentation_of: ../../daily/algorithm/LeafMaximumMergeProduct.hpp
---

隣接する二ブロックを結合し、左右のブロックそれぞれの最大葉値を掛けた費用を払う。正整数の葉列を一つの木に結合する最小総費用を求める。

## API

`eez::daily::leaf_maximum_merge_product(a)`

最小の内部ノード費用合計。 葉値は正。0 以下は `invalid_argument`。最小費用の合計が 64 bit で表せない場合は `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/LeafMaximumMergeProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(leaf_maximum_merge_product({6,2,4})==32);
}
~~~

## 成立する理由

局所最小の葉値 $v$ が初めてより大きな値の陰に入る際、相手は両隣の小さい方以上であり、それと直接組めばその下界を満たして他の最大値を変えない。非増加スタックで右隣が判明した局所最小を順次取り除く。最後に残った降順列では右端から左隣に併合する。

**関連問題：** [LC1130](https://leetcode.com/problems/minimum-cost-tree-from-leaf-values/)
