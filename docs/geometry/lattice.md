---
title: 格子点の数え上げ
documentation_of: ../../geometry/lattice.hpp
---

有限の長方形内で、論理式を満たす整数点の個数と座標和を求める。判定は整数演算のみで、浮動小数点による境界の丸め誤差はない。

## 使い方

```cpp
#include <iostream>
#include "geometry/lattice.hpp"

int main() {
    using namespace lattice;
    const auto x = X(), y = Y();
    const auto disk = sq(x) + sq(y) <= 25;
    const auto hole = sq(x - 1) + 4 * sq(y) <= 4;
    const auto region = disk && !hole;

    const Box box{-5, 5, -5, 5}; // x_min, x_max, y_min, y_max（両端を含む）
    const Z n = count_points(region, box);
    const auto s = sum_points(region, box);
    std::cout << str(n) << ' ' << str(s.sum_x) << ' ' << str(s.sum_y) << '\n';
}
```

- `count_points(region, box)` は個数だけ、`sum_points(region, box)` は `{count, sum_x, sum_y}` を返す。
- `contains(region, x, y)` は一点の所属判定。
- `X()`、`Y()` から、整数定数との四則演算、`sq(t)`、`pow(t, n)` で式を作る。`rat(p, q)` は正確な有理定数。`1/2` と書くと C++ が先に整数除算するため、`rat(1, 2)` を使う。
- 比較演算は `< <= > >= == !=`。比較結果を `&&`（積）、`||`（和）、`!`（補集合）、`^`（対称差）で合成できる。C++ の短絡評価ではなく、両側から条件式を構築する。
- 分母が 0 の点ではその**比較条件が偽**になる。否定するとその点も真になる。`!(y <= 1/x)` と `y > 1/x` は `x=0` で異なる。

### 領域の宣言例

```cpp
const auto ellipse   = 4 * sq(x) + 9 * sq(y) <= 36;
const auto parabola  = y >= sq(x) - 3;
const auto hyperbola = sq(y) - sq(x) >= 1;
const auto rational  = (x != 1) && (y <= (x + 2) / (x - 1));
const auto linear2   = (y <= 2*x + 1 || x < 0) && (y >= x || !(y <= 0));
const auto region    = (ellipse && !parabola) || (hyperbola && rational);
```

## 計算方法と使い分け

| 入力 | 自動選択する処理 | 計算量の目安 |
| --- | --- | --- |
| 半平面の共通部分 | 上下の直線包絡線と Euclid 型 floor sum | 条件数 $N$ に対しソート $O(N\log N)$、包絡線の切替ごとに整数二分探索と floor sum |
| 線形述語の 2-CNF | 直線の上下関係が変わる位置をイベントとして処理 | 直線の組を列挙するので最大 $O(N^2)$ イベント。交点探索・ソート・区間の floor sum が別途かかる。純粋な和集合も扱える |
| 円・楕円・放物線・双曲線など | 比較を整数多項式に直し、根の上下関係が不変な区間をまとめて走査 | 境界曲線の本数・次数・交点数と、各区間内での曲線の分割数に依存する |
| その他の多項式・有理式や複数のコールバック条件 | 座標を一列ずつ走査し、列内の符号が変わる位置を探索 | 式のサイズ・次数が一定でも、走査方向の列数に比例する。各列で全格子点を列挙するわけではない |

`Engine::automatic` が既定。`Engine::curves` は曲線処理を指定し、対応しない形は例外にする。`Engine::columns` は列ごとの処理を指定でき、比較検証にも便利。曲線処理が扱えるのは、各比較を展開した後で、全次数 2 以下または掃引軸に直交する変数について一次の形。必要に応じて x/y を交換する。有理式は分母の符号も条件にするため、曲線処理を使えるかは展開後の形で決まる。

`fast::count_halfplanes` は半平面の共通部分専用。`fast::count_2cnf` は線形述語の積（各節はリテラル1〜2個）や純粋な和集合専用。任意の論理式を自動で 2-CNF に変形する API ではない。

## 一般の凸・凹関数

`below(shape, floor_k, diff)` は `y <= f(x)` を表す。区間全体で凸または凹と分かっている関数について、以下の**正確な**コールバックを渡す。

- `floor_k(x, k)` は正整数 `k` に対する $\lfloor k f(x)\rfloor$。
- `diff(x, y, dy)` は $f(y)-f(x)-dy$ の符号（−1・0・1）。ここでの `x, y` はともに関数の引数。

```cpp
// f(x) = (x^2 + 1)/3
const auto f = [](ll x) { return Z(x) * x + 1; };
const auto region = below(Shape::convex,
    [f](ll x, Z k) { return floor_div(k * f(x), 3); },
    [f](ll x, ll y, Z dy) { return sign(f(y) - f(x) - 3 * dy); });
const auto n = count_points(region, {-100, 100, 0, 100});
```

単独のコールバック条件（またはその否定）は曲線としてまとめて処理できる。他の述語と混ぜると通常は列走査。高速化を試みるが、任意の凸関数で座標幅に対する劣線形時間を保証するわけではない。

ボックスを使わず floor sum を直接計算する場合は `fast::floor_sum(l,r,a,b,m)`、`fast::quadratic_floor_sum(l,r,a,b,c,m)`、`convex_floor_sum(l,r,shape,floor_k,diff)`。こちらの区間は **半開** `[l,r)`。一次の場合は Euclid 型で $O(\log |m|)$（多倍長の演算コストを除く）。

## 整数範囲・ビルド

- GCC/Clang の C++20、AVX2 不要。`daily/` や他のヘッダに依存しない。
- 座標は `long long`。空の `Box` は 0。非空の場合、x/y の上端に `LLONG_MAX`、y の下端に `LLONG_MIN` は指定できず、各軸の幅は `LLONG_MAX` 以下。
- 既定の `Z` は検査付き符号付き128ビット整数。最終結果が収まっても、途中の積や累乗があふれると `std::overflow_error` になる。
- より大きい中間値は、インクルード前に `EEZ_LATTICE_BIGINT` を定義して Boost.Multiprecision を使う。複数の翻訳単位で使う場合は定義をそろえる。出力の `str(z)` はどちらのモードでも同じ。
