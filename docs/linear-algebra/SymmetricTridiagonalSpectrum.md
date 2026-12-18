---
title: 実対称三重対角行列の固有値
documentation_of: ../../daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp
---

## 問題

実対称三重対角行列が与えられる。値以下の固有値の個数、または昇順で \(k\) 番目の固有値を求める。

## API

`SymmetricTridiagonalSpectrum(diagonal,off_diagonal), count_at_most(x), eigenvalue(k[,tolerance])`

対角列と、対角に隣接する片側の列を渡す。固有値の番号は 0 始まりで重複を含む。
\(\varepsilon\) は、最大の入力絶対値で正規化したときの二分法の幅。有限な `long double` を利用する。
丸めの影響で固有値の直近では個数の判定がずれることがある。厳密な区間保証や固有ベクトルは返さない。

## 計算量

構築・領域・個数判定 \(O(N)\)、固有値照会 \(O(N\log(1/\varepsilon+2))\)。

## 使用例

~~~cpp
#include "daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::SymmetricTridiagonalSpectrum a({2,2},{1});
    assert(std::abs(a.eigenvalue(0)-1)<1e-12L && a.count_at_most(2)==1);
}
~~~
