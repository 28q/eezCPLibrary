---
title: 一次床関数のモーメント
documentation_of: ../../daily/math/AffineFloorMoments.hpp
---

長さ $n$ の床関数列 $y_i=\lfloor(ai+b)/m\rfloor$（$0\le i<n$）と出力の法に対して、値の和、添字を重みとする和、二次の和を剰余で求める。

## API

- `affine_floor_moments(n,m,a,b,modulus)`：
  `n,m,modulus` は符号なし64ビット、`a,b` は符号付き64ビットです。
  `m` と `modulus` は正でなければならず、0なら `invalid_argument`。
  `n==0` または `modulus==1` なら、正の法を確認したうえで全フィールド0。$m$ は床の分母、`modulus` は出力だけに適用する法。負の分子の床は負の無限大方向に丸める。
- 結果の `sum` は $\sum_i y_i$、`index_weighted` は $\sum_i i y_i$、
  `binomial` は $\sum_i y_i(y_i-1)/2$、`squares` は $\sum_i y_i^2$。
  各値は `[0,modulus)` の剰余です。偶数法・合成数法も使えます。

係数を m でユークリッド除算し、正規化した単調列を等高線の位置で数え直します。
位置の列も一次床関数で、再帰ごとに法がユークリッドの互除法と同じ順に減ります。
時間と追加領域は $m\ge2$ で $O(\log m)$、$m=1$ は定数。内部計算には GCC / Clang の128ビット整数型を使う。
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
