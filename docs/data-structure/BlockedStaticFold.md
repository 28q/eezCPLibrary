---
title: 静的区間の順序付き集約
documentation_of: ../../daily/data-structure/BlockedStaticFold.hpp
---

固定配列と半開区間に対し、要素を左から順に結合した値を求める。
演算には結合則だけが必要で、可換性・冪等性・単位元は不要。

## API

- `BlockedStaticFold(values,op,block_size=32)`：入力は `std::vector<T>`。
  値 T はコピー構築でき、演算の結果を代入できること。デフォルト構築は不要。op は const 呼び出し可能な二項演算。ビルド後は値を内部に所有し、元の配列を編集しても結果は変わらない。
  ブロック長は正であること。0 は `std::invalid_argument`。
- `size()`：要素数。`fold(l,r)`：半開区間の集約。空区間は `nullopt`、
  逆転や範囲外は `std::out_of_range`。長さ 0 の配列でも `fold(0,0)` は有効。

ブロック長 $B$、ブロック数 $K=\lceil N/B\rceil$ に対し、構築と領域は $O(N+K\log K)$（値の操作を定数時間とした場合）。$K=1$ では $O(N)$、空列では定数。
2・3・4 個以上のブロックにまたがる非空照会では、それぞれ演算を1・2・3回行う。
同じブロック内では照会区間長 $L$ に対して厳密に $L-1$ 回（非空の場合）。
演算そのものや値のコピーの費用は型に依存します。

```cpp
#include <cassert>
#include <functional>
#include <string>
#include <vector>
#include "daily/data-structure/BlockedStaticFold.hpp"
int main() {
    const eez::daily::BlockedStaticFold table(
        std::vector<std::string>{"a","b","c"}, std::plus<std::string>{}, 2);
    assert(table.fold(1,3) == "bc");
    assert(!table.fold(1,1));
}
```
