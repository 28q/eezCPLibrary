---
title: 先行する大きな値の個数で二列に振り分ける
documentation_of: ../../daily/algorithm/GreaterCountStreamSplit.hpp
---

最初の二値を別々の列に置く。以降は新しい値より大きい値の個数が多い列に追加し、同数なら列長が短い方、長さも同じなら第一列を選ぶ。

## API

`eez::daily::greater_count_stream_split(a)`

二列それぞれに入った元の添字を順序通りに返す。 空列と一要素もそのまま扱える。等しい値は「大きい」に数えない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/GreaterCountStreamSplit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=greater_count_stream_split({2,1,3,3}); assert(p[0]==std::vector<int>({0,2}));
}
~~~

## 成立する理由

各値までの二列の出現数の差だけを Fenwick 木に持つ。列長の差から、その値以下の数の差を引くと、その値より大きい数の差になる。正負とタイブレークで選ぶと定義通りに振り分けられる。

**関連問題：** [LC3072](https://leetcode.com/problems/distribute-elements-into-two-arrays-ii/)
