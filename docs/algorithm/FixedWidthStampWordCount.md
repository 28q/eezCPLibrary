---
title: 固定幅の単色スタンプで全面を塗れる配色数を求める
documentation_of: ../../daily/algorithm/FixedWidthStampWordCount.hpp
---

長さ $N$ の空の列に、$M$ 色から選んだ幅 $K$ の単色スタンプを上書きできる。空白を残さず作れる相異なる最終配色を数える。

## API

`eez::daily::fixed_width_stamp_word_count(n, colors, width, mod)`

配色数を指定した正整数で割った余り。塗り順違いは数えない。 空列は空の配色が 1 通り。$M\ge0,K\ge1,\mathrm{mod}\ge1$。条件外は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FixedWidthStampWordCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(fixed_width_stamp_word_count(3,2,2,1000000007)==6);
}
~~~

## 成立する理由

最後のスタンプの幅だけ同じ色が連続する必要がある。逆に長さ $K$ の同色部分があれば、その左側の各点を左から右へ右向きに、右側の各点を右から左へ左向きに押し、最後に同色部分を塗れる。補集合の、どの連も長さ $K$ 未満である配色を末尾の連長で分類する。長さ $i\ge K$ では直前の $K-1$ 個の DP 値の和に $M-1$ を掛ければよい。

**関連問題：** [USACO 2018 January Gold Stamp Painting](https://usaco.org/index.php?page=viewproblem2&cpid=791)
