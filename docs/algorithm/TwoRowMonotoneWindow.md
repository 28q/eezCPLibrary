---
title: 各位置で二候補から選んで最長の非減少区間を復元する
documentation_of: ../../daily/algorithm/TwoRowMonotoneWindow.hpp
---

各位置に二つの整数がある。連続区間を一つ取り、位置ごとに一方を選んで非減少に並べられる最長区間と選び方を求める。

## API

`eez::daily::two_row_monotone_window(rows)`

0 始まり半開区間と、その各位置で選んだ行番号を返す。 各位置は array<int,2>。空入力は空区間。等値は許され、同長なら左端が最小の区間を優先する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、復元込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoRowMonotoneWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=two_row_monotone_window({ {2,1},{3,2},{1,1} }); assert(q.r-q.l==2);
}
~~~

## 成立する理由

前位置で選んだ行が決まれば、その値以下ではなくその値以上の今回値を使える。末尾行二通りごとの連続長と親を保存し、右端で最大になった経路をたどる。

**関連問題：** [LC2771](https://leetcode.com/problems/longest-non-decreasing-subarray-from-two-arrays/)
