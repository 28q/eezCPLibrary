---
title: 二種類の選択数下限を同時に満たす最小費用部分集合
documentation_of: ../../daily/algorithm/OverlappingApprovalQuotas.hpp
---

各要素は非負費用と二つの二値属性を持つ。選んだ要素の各属性が 1 である個数を独立に数える。 両属性の個数下限を満たす最小費用を求める。

## API

`minimum_approval_quota_cost(items, a, b)`。項目 `ApprovalItem{cost,first,second}` を高々一度選ぶ。下限は別々でよい。不可能なら `nullopt`。非負32ビット費用、項目数は $2^{32}-1$ 未満。

~~~cpp
#include "daily/algorithm/OverlappingApprovalQuotas.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<ApprovalItem> v{ {5,true,true}, {1,true,false}, {3,false,true} };
    assert(minimum_approval_quota_cost(v,1,1)==4);
}
~~~

## 正当性と計算量

両者が支持する品をちょうど $x$ 個買うと固定する。残りは片方専用の品をそれぞれ下限に足りない個数だけ安い順に買うのが最良。非負費用なのでどちらも支持しない品や過剰な専用品は不要。全 $x$ の最小を取る。

候補数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
