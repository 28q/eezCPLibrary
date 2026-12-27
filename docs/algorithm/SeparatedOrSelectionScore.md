---
title: 前後に K 項ずつ取った二つの OR の XOR を最大化する
documentation_of: ../../daily/algorithm/SeparatedOrSelectionScore.hpp
---

列から $2K$ 個の添字を順に選ぶ。前半 $K$ 個の OR と後半 $K$ 個の OR をそれぞれ作り、その XOR の最大値を求める。

## API

`eez::daily::separated_or_selection_score(values,k,bits)`

最大値、左右の OR、両組を分けられる境界位置を返す。 $1\le K\le N/2$、$0\le B\le10$、値は $[0,2^B)$。初めの組はすべて split より左、後の組は split 以降。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $U=2^B$ として $O(NKU+U^2)$ 時間、$O(KU)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeparatedOrSelectionScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=separated_or_selection_score({4,2,5,6,7},2,3); assert(q.value==2);
}
~~~

## 成立する理由

OR ごとに K 個を選べる最も早い接頭辞長と最も遅い接尾辞開始を独立に計算する。その境界が順序を保つ OR の組だけが両立し、個々の位置で二重の OR 全探索を繰り返す必要はない。

**関連問題：** [LC3287](https://leetcode.com/problems/find-the-maximum-sequence-value-of-array/)
