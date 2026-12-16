---
title: 一次床関数のモーメント
documentation_of: ../../daily/math/AffineFloorMoments.hpp
---

`daily/math/AffineFloorMoments.hpp` は
`y_i = floor((a*i+b)/m)`（`0 <= i < n`）の和・添字付き和・二次の和を計算します。

## API

- `affine_floor_moments(n,m,a,b,modulus)`：
  `n,m,modulus` は符号なし64ビット、`a,b` は符号付き64ビットです。
  `m` と `modulus` は正でなければならず、0なら `invalid_argument`。
  `n==0` の結果はすべて0です。床は負の入力でも切り捨て（負の無限大方向）です。
- 結果の `sum` は Σy_i、`index_weighted` は Σi y_i、
  `binomial` は Σy_i(y_i−1)/2、`squares` は Σy_i²。
  各値は `[0,modulus)` の剰余です。偶数法・合成数法も使えます。

係数を m でユークリッド除算し、正規化した単調列を等高線の位置で数え直します。
位置の列も一次床関数で、再帰ごとに法がユークリッドの互除法と同じ順に減ります。
時間と追加領域は O(log m)。
2や3で割る場合は整数の因子を先に割るため、法の下で逆元を必要としません。

```cpp
#include <cassert>
#include "daily/math/AffineFloorMoments.hpp"

int main() {
    // Floors: -1, 1, 2.
    const auto r = eez::daily::affine_floor_moments(3, 2, 3, -1, 12);
    assert(r.sum == 2 && r.index_weighted == 5);
    assert(r.binomial == 2 && r.squares == 6);
}
```

Library Checker の [Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear)
で確認できるのは `sum` の射影です。他の項は直接計算との比較で検証します。
