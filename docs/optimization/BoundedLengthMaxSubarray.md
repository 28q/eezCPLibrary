---
title: 長さ制約つき最大部分配列和
documentation_of: ../../daily/optimization/BoundedLengthMaxSubarray.hpp
---

符号付き整数列と長さの上下限に対して、長さが範囲内にある非空部分配列の和の最大値と対応する区間を求める。

## API

- `eez::daily::bounded_length_max_subarray(a,min_length,max_length)`：`int64_t` の列を受け取り、`{sum,left,right}` を返す。添字は0始まり。区間は $[\text{left},\text{right})$。同じ和なら `(left,right)` の辞書順が最小の区間を返す。
- 長さの上下限は両方を含む。最短長が0、または最長長が最短長未満なら `invalid_argument`。最短長が入力長を超える場合は `nullopt`。最長長が入力長より大きくてもよい。

## 制約（適用条件）

- 各接頭辞和と、許された区間の最大和が `int64_t` に収まらなければ `overflow_error`。最大ではない候補の和まで同じ型に収まる必要はない（下方向の範囲外候補は除外する）。全要素が負でも、空区間を代わりに返すことはない。
- $N$ を列長として時間 $O(N)$、領域 $O(N)$。区間の右端を動かし、許される左端の接頭辞最小値を単調キューで管理する。

## 使用例

~~~cpp
#include "daily/optimization/BoundedLengthMaxSubarray.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::int64_t a[]{-4, -1, -2, -1};
    const auto best = bounded_length_max_subarray(a, 2, 3);
    assert(best && best->sum == -3 && best->left == 1 && best->right == 3);
}
~~~
