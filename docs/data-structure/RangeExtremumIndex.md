---
title: 静的な区間の最小・最大位置
documentation_of: ../../daily/data-structure/RangeExtremumIndex.hpp
---

`daily/data-structure/RangeExtremumIndex.hpp` は配列を所有し、
半開区間内の最適要素の**位置**を返します。同値のときに最左・最右のどちらを選ぶか指定できます。

## API

- `RangeExtremumIndex<T, Compare = std::less<T>, Tie = ExtremumTie::earliest>(values, compare)`：
  `std::vector<T>` を受け取ります。`std::move` なら配列を複製しません。
  `Compare` は厳密弱順序を表し、const 呼び出しできる必要があります。
  最右は `ExtremumTie::latest`。添字は `int`、`vector<bool>` は非対応です。
- `arg_extremum(l,r)`：半開区間 `[l,r)` の最適位置。
  空区間は `nullopt`、範囲外や逆転区間は例外です。
- `extremum(l,r)`：同じ要素への読み取り専用ポインタ。空区間は `nullptr`。
- `values()`：所有配列の読み取り専用ビュー。`size()`：配列長。

各64要素ブロックの単調スタックをビット列で表し、
ブロックをまたぐ問い合わせは中間のブロックの疎テーブルと組み合わせます。
問い合わせは O(1)。ブロック数を B とすると、
前処理・領域は O(n+B log B) で、32ビット添字の範囲では O(n) です。

```cpp
#include <cassert>
#include <functional>
#include <vector>
#include "daily/data-structure/RangeExtremumIndex.hpp"

int main() {
    using namespace eez::daily;
    const RangeExtremumIndex<int,std::greater<int>,ExtremumTie::latest>
        maximum(std::vector<int>{5,2,5,1});
    assert(maximum.arg_extremum(0,4) == 2);
    assert(!maximum.arg_extremum(2,2));
}
```
