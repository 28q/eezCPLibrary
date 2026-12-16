---
title: 静的区間の順序付き集約
documentation_of: ../../daily/data-structure/BlockedStaticFold.hpp
---

`daily/data-structure/BlockedStaticFold.hpp` は、静的な配列の区間を
左から右の順序で集約します。演算には結合則だけが必要で、可換性や単位元は不要です。

## API

- `BlockedStaticFold(values,op,block_size=32)`：入力は `std::vector<T>`。
  T はコピー可能で、デフォルト構築は不要です。op は const 呼び出し可能な二項演算。
  ブロック長0は例外です。
- `size()`：要素数。`fold(l,r)`：半開区間の集約。空区間は `nullopt`、
  逆転や範囲外は例外です。

ブロック長を B、ブロック数を K とすると、構築と領域は O(n+K log K)。
ブロックをまたぐ問い合わせは演算3回以下、同じブロック内は O(B) です。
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
