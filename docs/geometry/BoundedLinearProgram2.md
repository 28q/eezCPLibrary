---
title: 変数の上下限制約・半平面制約付き 2 変数線形計画
documentation_of: ../../daily/geometry/BoundedLinearProgram2.hpp
---

整数係数の半平面と軸平行な箱で定まる連続領域で、線形目的関数を最大化します。
変数は整数に限定しません。有理数の厳密解と、それを証明する少数の制約を返します。

## API

`eez::daily::bounded_linear_program_2(box, inequalities, cx, cy, seed)` を呼び出します。

- `LinearBox2{xl, xr, yl, yr}` は両端を含む閉じた箱です。幅・高さが0の箱も扱います。
- `LinearInequality2{a,b,h}` は `a*x+b*y <= h` を表します。法線がゼロでも構いません。
- 目的関数は `cx*x+cy*y` です。同じ最大値なら、x が小さい点、その後 y が小さい点を選びます。
  `seed` は省略でき、答えではなく処理順を変えます。
- 結果の `point` は、実行可能なら座標を `{x,y,denominator}` で返します。
  実際の座標は両分子を共通の正の分母で割った値で、約分はしません。
  実行不能なら `std::nullopt` です。
- `certificate` は入力半平面の添字列です。実行可能なら高々2個、実行不能なら高々3個で、
  箱と列に含まれる制約だけから同じ最適点または実行不能性が得られます。

全ての係数・右辺・箱の境界・目的係数の絶対値は 2の30乗以下です。
範囲外は `std::out_of_range`、箱の上下限逆転は `std::invalid_argument` です。
演算は GCC / Clang の符号付き128ビット整数拡張を使います。

```cpp
#include "daily/geometry/BoundedLinearProgram2.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<LinearInequality2> h{ {2, 2, 3} };
    const auto r = bounded_linear_program_2({0, 2, 0, 2}, h, 1, 1);
    assert(r.point && r.point->x == 0);
    assert(2 * r.point->y == 3 * r.point->denominator); // (0, 3/2)
    assert(r.certificate.size() == 1 && r.certificate[0] == 0);
}
```

## アルゴリズムと計算量

制約をランダム順で追加します。現在の解が新しい制約に違反したときだけ、
新しい境界直線上で、前までの制約からパラメータの上下限を求め直します。
直線の傾きと目的係数から、どちらの端点が最適かが分かります。
境界と選んだ端点を定める制約は最適性を、下限・上限の食い違いを作る制約は実行不能性を証明します。

制約数 n に対して、均一なランダム順で期待 O(n) 時間、最悪 O(n²) 時間、O(n) メモリです。
検証には独立した全交点列挙を使い、返した証明の制約だけでも同じ答えになることを確認します。

参考：[Seidel, Small-dimensional linear programming and convex hulls made easy](https://doi.org/10.1007/BF02574699)。
