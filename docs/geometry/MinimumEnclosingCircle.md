---
title: 整数座標の最小包含円
documentation_of: //daily/geometry/MinimumEnclosingCircle.hpp
---

整数座標の点集合を含む最小の円を求めます。円周上かどうかの判定には浮動小数点を使いません。
重複点や、全点が同じ直線上にある場合にも対応します。

## API

`eez::daily` 名前空間にあります。

- `MinimumEnclosingCircle(points, seed)`：`std::span<const CirclePoint>` から構築します。
  `CirclePoint{x,y}` は `int64_t` の組です。構築値・照会値ともに各座標の絶対値は
  2の30乗以下とし、範囲外なら `std::out_of_range` を送出します。`seed` は省略できます。
- `support()`：円を定める最大3点の入力添字。返す span はオブジェクトが生存している間だけ有効です。
- `locate(p)`：`Location::inside`、`Location::boundary`、`Location::outside` のいずれかを厳密に返します。
- `center()`：中心の分子 `x_numerator`・`y_numerator` と共通分母 `denominator`。
  分母は正です。約分はしません。
- `approximate_radius()`：半径の `long double` 近似。厳密判定には `locate` を使ってください。

空入力では支持点は空、全照会が outside、中心と半径は `std::nullopt` です。
構築後は入力の点列を保持しておく必要はありません。

```cpp
#include "daily/geometry/MinimumEnclosingCircle.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<CirclePoint> p{ {0, 0}, {4, 0}, {0, 3}, {1, 1} };
    const MinimumEnclosingCircle circle(p);
    using L = MinimumEnclosingCircle::Location;
    assert(circle.locate({0, 0}) == L::boundary);
    assert(circle.locate({1, 1}) == L::inside);
    assert(circle.locate({4, 4}) == L::outside);
}
```

## 計算量

ランダム順の逐次構築で期待 O(n) 時間、作業メモリ O(n) です。
最悪時間の線形保証はありません。構築後の保持データと各照会は O(1) です。

円が新しい点を含まなければ、その点を円周上に固定して構築し直します。
支持点が2つなら直径の内積で、3つなら向き付き円内判定の行列式で位置を判定します。
行列式は正負の項を別々の符号なし128ビット整数に加算して比較します。
GCC / Clang の128ビット整数拡張を使いますが、SIMD は不要です。

参考：[Welzl, Smallest enclosing disks (balls and ellipsoids)](https://www.ibr.cs.tu-bs.de/courses/ws2122/ag/otherstuff/smallest-disk-welzl.pdf)。
検証：[Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle)。
