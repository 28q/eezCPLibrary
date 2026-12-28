---
title: 隣り合う二区間が接頭辞関係になる三分割を数える
documentation_of: ../../daily/algorithm/PrefixComparableThreeSplits.hpp
---

整数列を非空の3区間 A,B,C に区切る。A が B の接頭辞、または B が C の接頭辞である分割の個数を求める。

## API

`eez::daily::prefix_comparable_three_splits(a)`

両方を満たしても1回だけ数える。各分割は切れ目の位置で区別。 負の整数も扱い、ハッシュ衝突はない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixComparableThreeSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(prefix_comparable_three_splits({1,1,2,1})==2);
}
~~~

## 成立する理由

最初の切れ目 i を固定する。列全体と i からの接尾列それぞれの Z 配列を使えば、残りの切れ目ごとに接頭辞2条件を定数時間で検査できる。

**関連問題：** [LC3388](https://leetcode.com/problems/count-beautiful-splits-in-an-array/)
