---
title: 区間内の部分列を隣接 XOR で畳み込んだ最大値を求める
documentation_of: ../../daily/algorithm/PairwiseXorCollapseQueries.hpp
---

非負整数列に対し、指定区間の中で非空の連続部分区間を一つ選ぶ。隣接二項を一斉に XOR して列を一項短くする操作を繰り返した終値の最大を求める。

## API

`eez::daily::pairwise_xor_collapse_queries(values,ranges)`

各半開照会区間について、最大値と達成区間を返す。同点は左端・右端の辞書順。 値は uint32_t。各範囲は $0\le l<r\le N$。単なる全要素 XOR や好きな二点の XOR 最大値ではない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2+Q)$ 時間、$O(N+Q)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/PairwiseXorCollapseQueries.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=pairwise_xor_collapse_queries({2,8,4,32,16,1},{ {0,3},{1,5},{0,6} }); assert(q[0].value==12 && q[1].value==60 && q[2].value==60);
}
~~~

## 成立する理由

区間の終値は、右端を除く区間と左端を除く区間の終値の XOR である。区間内最大はその二つの区間内最大と両端を含む終値の三者で決まる。照会を左端別にまとめ、二次表を一行だけで更新する。

**関連問題：** [LC3277](https://leetcode.com/problems/maximum-xor-score-subarray-queries/)
