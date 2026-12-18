---
title: 折れ線の離散フレシェ距離と対応
documentation_of: ../../daily/geometry/DiscreteFrechet.hpp
---

2つの点列に対して、両方の連続した順序を保つ添字の対応のうち、対応点間の最大ユークリッド距離を最小にした値を求める。

## API

- `eez::daily::discrete_frechet(a,b,reconstruct=true)`：`distance_squared` は離散フレシェ距離の正確な平方値。復元が有効なら `correspondence` に0始まり添字の組を始点から順に並べる。無効なら対応列は空。
- 対応は両方の始点から終点まで進み、各ステップで一方または両方の添字を1増やす。どちらの点列でも点を飛ばさない。折れ線の辺内部は使わず、連続フレシェ距離は求めない。
- 片方だけが空なら `nullopt`。両方が空なら距離0・対応空。座標は `IntPoint` の $[-10^9,10^9]$。範囲の検査はしない。

両方の点列が非空なら点数 $N,M$ に対して時間 $O(NM)$。復元なしの追加領域は第2引数の長さに対して $O(M)$、復元ありは $O(NM)$。
復元表が大きすぎる場合は `length_error`。復元する対応の長さは高々 $N+M-1$。空の入力を含む場合は定数時間・空間。

## 適用例

「時刻のずれを許しながら、2つの移動軌跡が最大何メートル離れるかを最小化する対応を復元する」。

## 使用例

~~~cpp
#include "daily/geometry/DiscreteFrechet.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint a[]{ {0, 0}, {1, 0}, {2, 0}}, b[]{ {0, 0}, {2, 0}};
    const auto result = discrete_frechet(a, b);
    assert(result && result->distance_squared == 1);
    assert(result->correspondence.size() == 3);
}
~~~
