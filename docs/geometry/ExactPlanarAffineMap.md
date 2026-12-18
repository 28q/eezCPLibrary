---
title: 整数の対応点を通る平面アフィン変換
documentation_of: ../../daily/geometry/ExactPlanarAffineMap.hpp
---

## 問題

整数座標の対応点の列 $(p_i,q_i)$ に対して、すべての $p_i$ を対応する $q_i$ に写すアフィン変換を求める。
存在しない場合はその旨を返す。回転・拡大縮小に限らず、せん断や次元のつぶれる変換も許す。

## API

- `eez::daily::ExactPlanarAffineMap::fit(pairs)`：`PlanarAffineCorrespondence{source,target}` の列から変換を返す。矛盾があれば `nullopt`。
- `apply(p)`：点を写した有理座標を `RationalPlanarImage{numerator,denominator}` で返す。分子の両座標を共通の正の分母で割る。各座標を個別に既約化はしない。
- 変換は $q_0 + A(p-p_0)/d$。基準点の組 $p_0,q_0$ は `source_anchor()` と `target_anchor()`、整数行列 $A$ は `linear_numerator()`、分母 $d$ は `denominator()`。
- `source_rank()` は入力点のアフィン包の次元。2なら写像が一意、1なら最初の非零差分の $x$ 成分が非零なら $x$ 軸、そうでなければ $y$ 軸だけを参照する一例。0なら定数写像。
  これは入力側のランクであり、出力が一直線や1点に潰れる場合も2になり得る。空入力は例外的に恒等写像でランク0。
- 入力および評価点の各座標は $[-500000,500000]$。範囲外は `invalid_argument`。出力はこの範囲である必要はない。

~~~cpp
#include "daily/geometry/ExactPlanarAffineMap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const PlanarAffineCorrespondence p[]{ { {0,0}, {1,0} }, { {2,0}, {2,0} }, { {0,1}, {2,1} } };
    const auto map = ExactPlanarAffineMap::fit(p);
    assert(map && map->source_rank() == 2);
    const auto q = map->apply({1,0});
    assert(q.numerator.x == 3 && q.numerator.y == 0 && q.denominator == 2);
}
~~~

## 計算量

差分ベクトルの基底を取り、行列式を使って係数を求める。その後、全点を有理数で照合する。
点の組数 $N$ に対して構築時間 $O(N)$、追加領域 $O(1)$。空入力の構築と1点の評価は $O(1)$。
