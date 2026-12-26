---
title: 窓最小値の逐次削除で取り除いた値幅を最小にする
documentation_of: ../../daily/algorithm/WindowMinimumRemovalSpread.hpp
---

現存する長さ $K$ の窓を選び、その最小要素を一個取り除く。同値最小は任意に選べる。この操作を $Q$ 回行い、取り除いた値の最大値と最小値の差を最小化する。

## API

`eez::daily::window_minimum_removal_spread(a, width, q)`

最小の値幅。規定回数の操作が不可能なら `nullopt`。 幅と回数はともに正、非正なら `invalid_argument`。差は 64 bit。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/WindowMinimumRemovalSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(window_minimum_removal_spread({1,4,2,5},2,2)==1);
}
~~~

## 成立する理由

取る値の下限候補 $y$ を元の値から列挙する。$y$ 未満の点を含む窓では取れないため、$y$ 以上の極大連続区間ごとに独立になる。長さ $s$ の区間からは最大 $s-K+1$ 個を取れ、値が小さい順にそれだけ取ることも可能。全区間からの候補の $Q$ 番目と $y$ の差を比較する。最適解の実際の最小値も $y$ として試すので答えを逃さない。

**関連問題：** [ARC098E](https://atcoder.jp/contests/arc098/tasks/arc098_c)
