---
title: 固定半径の円板に入る点の最大個数
documentation_of: ../../daily/geometry/FixedRadiusDisk.hpp
---

整数座標の点列と固定半径に対して、その閉円板で覆える入力点の最大個数と、それを達成する中心を数値計算で求める。

## API

- `eez::daily::max_fixed_radius_disk(points,radius)`：`IntPoint` の列を受け取り、`RealPoint` の中心 `center` と整数の個数 `covered` を返す。点がなければ `nullopt`。
- 同じ座標の入力点が複数ある場合も、入力点ごとに数える。半径0を許す。半径が非有限または負なら、点列が空でも `invalid_argument`。
- 各座標は $[-10^9,10^9]$ を使う。範囲は検査しない。角度と中心は `long double` で計算する。
返す個数は、その中心に対して丸めを見込んだ許容値つきの距離比較で数え直した値。境界にごく近い点について、厳密な分類や最適個数は保証しない。

円板の境界上に1点を置き、他の点を含む中心の角度区間を列挙して掃引する。
入力点数 $N\ge2$ で時間 $O(N^2\log N)$、追加領域 $O(N)$。点が0個・1個なら定数時間。半径が $3\cdot10^9$ 以上なら、座標範囲内のどの入力点を中心に選んでも全点が入るため、先頭点を中心として定数時間で返す。

## 使用例

~~~cpp
#include "daily/geometry/FixedRadiusDisk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> p{ {0, 0}, {0, 0}, {5, 0}};
    const auto result = max_fixed_radius_disk(p, 0);
    assert(result && result->covered == 2);
}
~~~
