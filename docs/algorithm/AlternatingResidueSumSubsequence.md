---
title: 隣り合う採用値の和が全て同じ剰余になる最長部分列を求める
documentation_of: ../../daily/algorithm/AlternatingResidueSumSubsequence.hpp
---

整数列と法が与えられる。採用した各隣接対の和が全て同じ剰余となる最長の添字部分列を求める。

## API

`eez::daily::alternating_residue_sum_subsequence(a,mod)`

residue と選択した indices。長さ1の場合は隣接対の条件は自動的に成立。 法は正。負値は非負剰余へ正規化。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる剰余数 $D$ として $O(N\log N+ND)$ 時間、$O(N+D^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingResidueSumSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=alternating_residue_sum_subsequence({1,2,3,4,5},2); assert(q.indices.size()==5 && q.residue==1);
}
~~~

## 成立する理由

連続する二つの隣接和の剰余が等しいことは、2つ離れた値の剰余が等しいことと同値。よって2種類の剰余の交互列として、末尾剰余と相方別に最大長を保てる。最良の二値のみを順に走査して実現添字を取り出す。

**関連問題：** [LC3202](https://leetcode.com/problems/find-the-maximum-length-of-valid-subsequence-ii/)
