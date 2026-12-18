---
title: 実対称三重対角行列の固有値
documentation_of: ../../daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp
---

## 問題

実対称三重対角行列が与えられる。値以下の固有値の個数、または昇順で \(k\) 番目の固有値を求める。

## API

`SymmetricTridiagonalSpectrum(diagonal,off_diagonal), count_at_most(x), eigenvalue(k[,tolerance])`

対角列と、上側か下側のどちらか一方の隣接列を `std::vector<long double>` で渡す。隣接列の長さは \(\max(N-1,0)\)。固有値は重複も数え、番号は0始まり。`size()` は行列の次数。
行列要素は有限で、形状不一致・非有限の要素は `std::invalid_argument`。照会の閾値では NaN のみ拒否し、正負の無限大はそれぞれ全数・0。空行列では個数0、どの固有値添字も範囲外。
固有値照会の \(\varepsilon\) は最大入力絶対値で正規化した座標での二分停止幅。\(0<\varepsilon<1\) で、既定は機械イプシロンの64倍。添字の範囲外は `std::out_of_range`、許容値違反は `std::invalid_argument`、再スケールが非有限なら `std::overflow_error`。丸めで固有値の直近では個数がずれ得る。厳密な誤差保証や固有ベクトルは返さない。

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
