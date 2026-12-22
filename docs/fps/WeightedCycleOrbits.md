---
title: 重み付きネックレス・ブレスレットの数え上げ
documentation_of: ../../daily/fps/WeightedCycleOrbits.hpp
---

## 問題

正の重さ $w$ ごとに、重さ $w$ のビーズの色数 $a_w$ が与えられる。同じ色は何回でも使える。全重さ $s$ の**空でない**輪の個数を、すべての $0\le s<N$ について求める。係数は $998244353$ で割った余り。

- ネックレス：回転で一致する輪を同じとみなす。
- ブレスレット：回転または裏返しで一致する輪を同じとみなす。
- 原始的な輪：より短い色列の $k\ge2$ 回の繰り返しでない輪。例えば、赤・赤は除くが、同じ重さでも赤・青は残す。

## API

`weighted_cycle_orbits(a)` に長さ $N$ の係数列を渡す。戻り値の次の 4 列はいずれも長さ $N$ で、添字はビーズ**個数**ではなく**全重さ**。

|列|同一視する操作|対象|
|---|---|---|
|`necklaces`|回転|すべて|
|`bracelets`|回転・裏返し|すべて|
|`primitive_necklaces`|回転|原始的な輪のみ|
|`primitive_bracelets`|回転・裏返し|原始的な輪のみ|

$N=0$ は空の結果。$a_0\ne0$ は `invalid_argument`、$N>2^{22}$ は `length_error`。空の輪は数えないので、どの列も定数項は $0$。

## 考え方と計算量

$A(x)=\sum_{w\ge1}a_w x^w$、$T=A(x^2)$ とする。鏡映で対になるビーズは**同じ色**なので、その一組は $A(x)^2$ でなく $T$ で数える。

ビーズ数が奇数の鏡映では中央に 1 個、偶数の 2 種類の鏡映では中央に 2 個または 0 個が固定される。鏡映の寄与を個数ごとに平均して足すと $R=(A+(A^2+T)/2)/(1-T)$。回転による個数列を $C=\mathrm{cycle}(A)$ とすると、Burnside の補題よりブレスレットの個数列は $(C+R)/2$。

どの輪も原始的な輪の繰り返しに一意に分解でき、裏返しても繰り返し回数は変わらない。各全重さの個数から、その真の約数に対応する原始的な輪を引いて原始数を得る。

時間 $O(N\log N)$、追加領域 $O(N)$。ビーズ数だけが固定された一様な色集合の単一クエリには [NecklaceBraceletCount](https://28q.github.io/eezCPLibrary/daily/math/NecklaceBraceletCount.hpp.html) も使える。

## 使用例

~~~cpp
#include "daily/fps/WeightedCycleOrbits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    Series a(5); a[1]=a[2]=1;
    auto r=weighted_cycle_orbits(a);
    assert(r.necklaces[4]==3); // 1111, 112, 22
    assert(r.primitive_bracelets[4]==1); // 112 だけ

    Series b(7); b[1]=2; // 全色の重さが 1
    auto s=weighted_cycle_orbits(b);
    assert(s.necklaces[6]==14 && s.bracelets[6]==13);
    assert(s.primitive_necklaces[6]==9 && s.primitive_bracelets[6]==8);
}
~~~
