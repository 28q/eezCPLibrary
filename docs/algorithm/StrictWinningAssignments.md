---
title: 全添字で A[p_i] > B_i を満たす全単射の個数
documentation_of: ../../daily/algorithm/StrictWinningAssignments.hpp
---

同長の整数列 $A,B$ に対し、すべての添字 $i$ で $A_{p_i}>B_i$ を満たす添字の順列 $p$ の個数を指定法で求める。同値の要素も元の添字で区別する。

関連する一般版: [全添字で厳密不等式を満たす割当の個数](ConstrainedArrangementGoals.hpp.html#count-reorders-winning-at-every-position)。

## API

`strict_winning_assignments(own,opponent,mod=1000000007)`。同値の要素も元の添字で区別。異なる長さは 0、空対空は 1 の剰余。法は正32ビット、列長は32ビット以内。

~~~cpp
#include "daily/algorithm/StrictWinningAssignments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{3,4,5},b{1,2,4}; assert(strict_winning_assignments(a,b)==2);
}
~~~

## 正当性と計算量

$B$ を降順に処理する。先に割り当てた $A$ の要素は、現在の $B$ の要素よりも必ず大きい。従って選択肢数は $A$ の要素のうち現在の $B$ の要素より大きい個数から使用済み個数を引いた値。各段階の選択肢数の積を求める。

時間 $O(N\log N)$、空間 $O(N)$。
