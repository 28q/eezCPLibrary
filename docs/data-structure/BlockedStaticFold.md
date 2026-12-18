---
title: 静的区間の順序付き集約
documentation_of: ../../daily/data-structure/BlockedStaticFold.hpp
---

固定配列と半開区間に対し、要素を左から順に結合した値を求める。
演算には結合則だけが必要で、可換性・冪等性・単位元は不要。

## API

- `BlockedStaticFold(values,op,block_size=32)`：入力は `std::vector<T>`。
  T はコピー可能で、デフォルト構築は不要です。op は const 呼び出し可能な二項演算。
  ブロック長は正であること。0 は `std::invalid_argument`。
- `size()`：要素数。`fold(l,r)`：半開区間の集約。空区間は `nullopt`、
  逆転や範囲外は `std::out_of_range`。長さ 0 の配列でも `fold(0,0)` は有効。

ブロック長を B、ブロック数を K とすると、構築と領域は O(n+K log K)。
ブロックをまたぐ問い合わせは演算 3 回以下。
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
