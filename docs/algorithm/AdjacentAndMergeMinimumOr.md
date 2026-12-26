---
title: 隣接AND縮約で残る列のORを最小化する
documentation_of: ../../daily/algorithm/AdjacentAndMergeMinimumOr.hpp
---

符号なし32ビット列の隣接対をビットANDに置き換えて一個に縮める。高々 $K$ 回の縮約後、列全体のORの最小値を求める。

## API

`eez::daily::adjacent_and_merge_minimum_or(a,k)`

最小OR `value`、各縮約ブロックの排他的右端 `ends`。 負の予算は `invalid_argument`。空列は0。ブロック内を任意順で縮約すればよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NB)$ 時間・出力を含め $O(N)$ 空間。$B=32$。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentAndMergeMinimumOr.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=adjacent_and_merge_minimum_or({3,5,3,2,7},2);
    assert(x.value==3);
}
~~~

## 成立する理由

残す要素は連続ブロックのAND。消したいビット集合を固定し、そのビットがすべて消えた最初の位置で切るとブロック数が最大になる。早く切っても次の有効区間を左に延長でき、未完成の末尾は直前のブロックへ付け足せる。ブロック数が必要数以上なら消せるので、最上位ビットから順に試す。

**関連問題：** [LC3022](https://leetcode.com/problems/minimize-or-of-remaining-elements-using-operations/)
