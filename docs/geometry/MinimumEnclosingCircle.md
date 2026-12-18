---
title: 整数座標の最小包含円
documentation_of: ../../daily/geometry/MinimumEnclosingCircle.hpp
---

整数点集合に対して、全点を含む最小円の支持点と有理数の中心を求める。円と照会点の位置関係は厳密に判定する。
重複点や、全点が同じ直線上にある場合にも対応します。

## API

`eez::daily` 名前空間にあります。

- `MinimumEnclosingCircle(points, seed)`：`std::span<const CirclePoint>` から構築します。
  `CirclePoint{x,y}` は `int64_t` の組です。構築値・照会値ともに各座標の絶対値は
  $2^{30}$ 以下とし、範囲外なら `out_of_range`。`seed` は並べ替え用の `uint64_t` で、既定値は固定。
- `support()`：円を定める最大3点の元の0始まり添字。支持点はすべて円周上にあるが、円周上の入力点をすべて列挙するわけではない。結果は内部データへの `span`。
- `locate(p)`：`Location::inside`、`Location::boundary`、`Location::outside` のいずれかを厳密に返します。
- `center()`：中心の分子 `x_numerator`・`y_numerator` と共通分母 `denominator`。
  分母は正です。約分はしません。
- `approximate_radius()`：半径の `long double` 近似。厳密判定には `locate` を使ってください。

空入力では支持点は空、有効範囲の照会点はすべて `outside`、中心と半径は `nullopt`。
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

点数 $N>0$ で、ランダムな並べ替えに対する期待構築時間 $O(N)$、作業領域 $O(N)$。
3重の逐次走査による最悪時間の上界は $O(N^3)$。固定seedで任意の入力に対する線形時間の保証はない。空入力の構築・構築後の保持領域・各照会は $O(1)$。

円が新しい点を含まなければ、その点を円周上に固定して構築し直します。
支持点が2つなら直径の内積で、3つなら向き付き円内判定の行列式で位置を判定します。
行列式は正負の項を別々の符号なし128ビット整数に加算して比較します。
GCC / Clang の128ビット整数拡張を使いますが、SIMD は不要です。

参考：[Welzl, Smallest enclosing disks (balls and ellipsoids)](https://www.ibr.cs.tu-bs.de/courses/ws2122/ag/otherstuff/smallest-disk-welzl.pdf)。
検証：[Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle)。
