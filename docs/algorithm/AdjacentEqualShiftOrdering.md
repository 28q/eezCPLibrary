---
title: 隣接する二点の同量増減で非減少列を作る
documentation_of: ../../daily/algorithm/AdjacentEqualShiftOrdering.hpp
---

整数列の隣り合う二要素を一緒に1増やすか1減らす。有限回の操作で非減少にできるかと、その手順を求める。

## API

`eez::daily::adjacent_equal_shift_ordering(a)`

各隣接対に加える符号付きの回数。不能なら `nullopt`（最少回数ではない）。 途中で負になってよい。空列・一点列の手順は空。出力は64ビット。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentEqualShiftOrdering.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=adjacent_equal_shift_ordering({4,1,2});
    assert(x && x->size()==2 && !adjacent_equal_shift_ordering({2,1}));
}
~~~

## 成立する理由

交互和 $S=a_0-a_1+\cdots$ は変わらない。偶数長の非減少列では $S\le0$ が必要で、条件を満たせば末尾だけ $-S$、他を0にする。奇数長では全点を $S$ にする。いずれも左端から必要量を隣接対に足すと、最後の点は交互和により目標と一致する。

**関連問題：** [CF1816C](https://codeforces.com/problemset/problem/1816/C)
