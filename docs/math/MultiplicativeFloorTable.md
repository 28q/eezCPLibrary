---
title: 乗法的関数の商列累積和
documentation_of: ../../daily/math/MultiplicativeFloorTable.hpp
---

`daily/math/MultiplicativeFloorTable.hpp` は、
固定した N に対する全ての異なる `floor(N/i)` で乗法的関数の累積和を求めます。
乗法性が必要なのは互いに素な引数同士だけです。素数冪の値は自由に指定できます。

## API

- `MultiplicativeFloorTable<T>(N, zero, one, prime_power, prime_prefix, max_entries)`：
  `prime_power(p,e,power)` は f(p^e)（`power=p^e`）、
  `prime_prefix(v)` は v 以下の素数 p についての Σf(p) を返します。
  f(1)=`one` とします。係数型は可換環で、割り算や逆元は不要です。
  N・商・素数冪は符号なし64ビット。商数の上限は既定で400万、
  上限超過は `length_error`。N=0 の表は空です。
- `size()`：表の件数。`quotient_at(i)`：0始まり・降順の第 i の商。
  範囲外は例外です。
- `at(v)`：1から v までの累積和。`at(0)` は `zero`。
  0でも表の商でもない v は例外です。

先に素数だけの和を並べ、最小素因子を大きい方から順に加えます。
素数冪と、より大きな素因子だけを持つ余因子を組み合わせるので、各合成数は1回だけ加わります。
コールバックの内部計算を除き、前処理は O(N^(3/4)) 回以下の環演算、
領域は O(√N)、参照は O(1) です。

```cpp
#include <cassert>
#include <cstdint>
#include "daily/math/MultiplicativeFloorTable.hpp"

int main() {
    using U = std::uint64_t;
    // f(n) = number of divisors, so f(p^e) = e+1 and f(p) = 2.
    const eez::daily::MultiplicativeFloorTable<int> table(
        10, 0, 1, [](U, U e, U) { return int(e)+1; },
        [](U x) { return 2*((x>=2)+(x>=3)+(x>=5)+(x>=7)); });
    assert(table.at(10) == 27 && table.at(5) == 10);
}
```

大きな N の素数の重み付き累積和には、
[`PrimeFloorTable`](PrimeFloorTable.md) の結果を組み合わせて渡せます。
