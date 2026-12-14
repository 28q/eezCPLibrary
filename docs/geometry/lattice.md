---
title: 格子点の数え上げ
documentation_of: ../../geometry/lattice.hpp
---

有限の長方形内で、論理式を満たす整数点の個数と座標和を求める。判定は整数演算のみで、浮動小数点による境界の丸め誤差はない。

## 目的から選ぶ API

すべて `#include "geometry/lattice.hpp"` と `using namespace lattice;` で利用できる。**総和は半開区間 `[l,r)`、Box は両端を含む**。総和の戻り値は `Z`。負の分子・分母でも数学的な床を取る。

| 欲しいもの | 関数 | 意味 |
| --- | --- | --- |
| 一次の床関数和 | `floor_sum(l,r,a,b,m)` | $\sum \lfloor (ai+b)/m\rfloor$ |
| 平方根を掛けた床関数和 | `sqrt_floor_sum(l,r,D)` | $\sum \lfloor i\sqrt D\rfloor$ |
| 一次式をそのまま指定 | `floor_sum(l,r,expr)` | $\sum \lfloor f(i)\rfloor$。変数は X()、定数分母、二次無理数可 |
| 二次の床関数和 | `quadratic_floor_sum(l,r,a,b,c,m)` | $\sum \lfloor(ai^2+bi+c)/m\rfloor$ |
| 独自の凸・凹関数 | `convex_floor_sum(l,r,shape,floor_k,diff)` | 末尾のコールバック例を参照 |
| 領域内の点数 | `count_points(region,box)` | 自動で計算経路を選択 |
| 点数と座標和 | `sum_points(region,box)` | `{count,sum_x,sum_y}` |
| 一点の判定 | `contains(region,x,y)` | bool |
| 一次式の専用経路を指定 | `count_halfplanes(region,box)` / `count_2cnf(region,box)` | 対象外の構文は例外 |

従来の `fast::floor_sum`、`fast::quadratic_floor_sum`、`fast::count_halfplanes`、`count_2cnf` は同一の関数を指す。名前空間で速度は変わらない。一次の床関数和は Euclid 型で $O(\log(2+|m|))$ 回の整数演算。

## 二次無理数を含む一次式

[ABC488 G](https://atcoder.jp/contests/abc488/tasks/abc488_g) で求める $\sum_{i=1}^N\lfloor i\sqrt A\rfloor$ は以下のどれでも計算できる。点数だけ欲しいときは最初の方法が最短。

```cpp
using namespace lattice;
ll N = 98451415, A = 98024157;
auto x = X(), y = Y();
auto u = sqrt_floor_sum(1, N+1, A);
auto v = floor_sum(1, N+1, sqrt_expr(A)*x);
auto region = y <= sqrt_expr(A)*x;
auto w = count_points(region, Box(1, N, 1, 31623LL*N)); // A <= 10^9
// u == v && v == w, u % 998244353 == 491362497

auto p = (sqrt_expr(2)+1)*x + (2-sqrt_expr(2))*y <= 3*sqrt_expr(2)+4;
auto q = y > sqrt_expr(3)*x;
auto n = count_points(p && q, {-1000,1000,-1000,1000});
auto z = floor_sum(-100,101, ((2*x+3)*sqrt_expr(5)+3*x-2)/7);
```

- `sqrt_expr(D)` は非負整数 D の正確な平方根。完全平方数は整数に簡約する。`isqrt(D)` は床を取った整数を返す。
- 1つの比較で使える無理数は同一の二次体に属するもの。例えば √8 と √2 は一緒に使える。√2 と √3 は別々の比較で使い、論理演算で合成できる。単一の算術式での独立な根号の混在、展開後の無理数を含む非一次の分子は `std::invalid_argument`。負の根号は `std::domain_error`。
- 定数分母を含む一次式の総和も同様に扱える。`floor_sum(l,r,expr)` は変数分母と定義域の穴がある式には使えない。
- Box 上の比較を $P(x,y)+Q(x,y)\sqrt D\leq 0$ とする。$H=\max |Q|$ は四隅で計算できる。連分数の隣接する近似分数の行列式は ±1。分母が初めて H を超える中間近似分数を選ぶと、これと √D の間に分母 H 以下の有理数は存在せず、選んだ端点も分母 H 以下の数と一致しない。よって $-P/Q$ との大小は全格子点で保存される。Q=0 の点は P だけで決まる。変換は箱ごとに行い、異なる Box に同じ Region を再利用できる。整数平方根の計算後に $O(\log(2+H))$ ステップを要する。
- 単独の `v*y*y <= u*x*x`（u,v>0）も、各軸の符号が決まる箱なら上記の一次処理に帰着する。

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

単一の半平面は箱との交差を直接計算する。軸に平行な楕円・円の中心が整数座標で Box の中心と一致する場合、第一象限相当の部分と軸上を分けて処理し、残る3象限は対称性を使う。点数だけの一次床関数和では中間値の上限から64・128ビットの反復法を選び、範囲外なら広い整数の経路を使う。曲線の近似帯の両端は、線形合同式の余りが幅未満になる最初の位置を Euclid 型の再帰で両方向から求める。

| 入力 | 自動選択する処理 | 計算量の目安 |
| --- | --- | --- |
| 半平面の共通部分 | 上下の直線包絡線と Euclid 型 floor sum | 条件数 $N$ に対しソート $O(N\log N)$、包絡線の切替ごとに整数二分探索と floor sum |
| 線形述語の 2-CNF | 直線の上下関係が変わる位置をイベントとして処理 | 直線の組を列挙するので最大 $O(N^2)$ イベント。交点探索・ソート・区間の floor sum が別途かかる。純粋な和集合も扱える |
| 円・楕円・放物線・双曲線など | 比較を整数多項式に直し、根の上下関係が不変な区間をまとめて走査 | 境界曲線の本数・次数・交点数と、各区間内での曲線の分割数に依存する |
| その他の多項式・有理式や複数のコールバック条件 | 座標を一列ずつ走査し、列内の符号が変わる位置を探索 | 式のサイズ・次数が一定でも、走査方向の列数に比例する。各列で全格子点を列挙するわけではない |

`Engine::automatic` が既定。`Engine::curves` は曲線処理を指定し、対応しない形は例外にする。`Engine::columns` は列ごとの処理を指定でき、比較検証にも便利。曲線処理が扱えるのは、各比較を展開した後で、全次数 2 以下または掃引軸に直交する変数について一次の形。必要に応じて x/y を交換する。有理式は分母の符号も条件にするため、曲線処理を使えるかは展開後の形で決まる。

`count_halfplanes` は半平面の共通部分専用。`fast::count_2cnf` は線形述語の積（各節はリテラル1〜2個）や純粋な和集合専用。任意の論理式を自動で 2-CNF に変形する API ではない。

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


## 整数範囲・ビルド

- GCC/Clang の C++20、AVX2 不要。`daily/` や他のヘッダに依存しない。
- 座標は `long long`。空の `Box` は 0。非空の場合、x/y の上端に `LLONG_MAX`、y の下端に `LLONG_MIN` は指定できず、各軸の幅は `LLONG_MAX` 以下。
- 既定の `Z` は通常の演算で符号付き128ビットを使い、収まらない演算や広いオペランドだけを符号付き256ビットで処理する。値が再び小さくなれば128ビットの経路に戻る。式を作るときから適用され、最終結果も256ビットのまま出力できる。値の範囲は $[-2^{255},2^{255}-1]$。中間値がこの範囲を超える場合は `std::overflow_error`。長い積は `Z(a)*b*c` のように書き、C++ 組み込み型での先行オーバーフローを避ける。整数 Z 自体のゼロ除算は `std::domain_error`。
- より大きい中間値は、インクルード前に `EEZ_LATTICE_BIGINT` を定義して Boost.Multiprecision を使う。複数の翻訳単位で使う場合は定義をそろえる。出力の `str(z)` はどちらのモードでも同じ。
