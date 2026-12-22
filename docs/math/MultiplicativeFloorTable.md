---
title: 乗法的関数の商列累積和
documentation_of: ../../daily/math/MultiplicativeFloorTable.hpp
---

## 問題

整数 $N\ge0$ と乗法的関数 $f$ に対して、相異なる正の商 $v=\lfloor N/i\rfloor$ ごとに $\sum_{m=1}^{v} f(m)$ を求める。
乗法性が必要なのは互いに素な引数同士だけです。素数冪の値は自由に指定できます。

## API

- `MultiplicativeFloorTable<T>(N, zero, one, prime_power, prime_prefix, max_entries)`：
  `prime_power(p,e,power)` は f(p^e)（`power=p^e`）、
  `prime_prefix(v)` は v 以下の素数 p についての Σf(p) を返します。
  f(1)=`one` とします。係数型は可換環で、割り算や逆元は不要です。
  N・商・素数冪は符号なし64ビット。商数の上限は既定で400万、
  上限超過は `length_error`。N=0 の表は空です。
- `size()`：表の件数。`quotient_at(i)`：0始まり・降順の第 i の商。
  添字の範囲外は `std::out_of_range`。
- `at(v)`：1から v までの累積和。`at(0)` は `zero`。
  0でも表の商でもない $v$ は `std::out_of_range`。
  `prime_prefix` の計算はライブラリが行うのではなく、呼び出し側で用意します。両コールバックの $p$ について `prime_power(p,1,p)` と `prime_prefix` の項が同じ重みを表す必要があります。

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

素数上で同じ値をとる完全乗法的な重みが用意できる場合は、同じ $N$ の
[`PrimeFloorTable`](https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html) を作り、`prime_prefix(v)` に `table.at(v)` を渡せます。
このとき完全乗法性を課すのは `PrimeFloorTable` 側の補助重みだけで、`prime_power` 側には課しません。
