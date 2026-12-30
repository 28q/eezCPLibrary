---
title: 不等式を満たす格子点の個数・座標和
documentation_of: ../../fast/geometry/lattice.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 格子点を探す閉じた長方形と、座標 x,y に対する条件の論理式が与えられます。

### 求めるもの

- 条件を満たす整数の組 (x,y) の個数を求めます。必要なら x 座標の総和と y 座標の総和も返します。

## 制約（適用条件）

- 長方形の四辺は含みます。境界の等号は、指定した比較演算に従います。
- 扱える式・計算量は一次式、曲線、汎用凸・凹関数で異なります。任意の曲線を一律に高速化するものではありません。

## API

```cpp
#include "fast/geometry/lattice.hpp"
using namespace lattice;
```

### 床関数和

区間は **半開区間 `[l, r)`**。戻り値は `Z`。<br>
分子や分母が負でも、負の無限大に向かって切り下げる。

| 関数 | 床を取る式 |
| --- | --- |
| `floor_sum(l,r,a,b,m)` | $(ai+b)/m$ |
| `sqrt_floor_sum(l,r,D)` | $i\sqrt D$ |
| `floor_sum(l,r,expr)` | 一次式 `expr` |
| `quadratic_floor_sum(l,r,a,b,c,m)` | $(ai^2+bi+c)/m$ |
| `convex_floor_sum(l,r,shape,floor_k,diff)` | 凸・凹関数 |

一次の床関数和には Euclid 型のアルゴリズムを使う。<br>
整数演算の回数は $O(\log(2+|m|))$。

### 格子点

`Box(x_min, x_max, y_min, y_max)` は **両端を含む**。

| 関数 | 用途 |
| --- | --- |
| `count_points(region,box)` | 点数 |
| `sum_points(region,box)` | 点数と座標和 |
| `contains(region,x,y)` | 一点の所属判定 |
| `count_halfplanes(region,box)` | 半平面の共通部分 |
| `count_2cnf(region,box)` | 一次の 2-CNF など |

`sum_points` は `{count, sum_x, sum_y}` を返す。<br>
`contains` の戻り値は `bool`。

次の4関数は、従来どおり `fast::` を付けても呼び出せる。<br>
どちらの書き方でも実行速度は変わらない。

- `fast::floor_sum`
- `fast::quadratic_floor_sum`
- `fast::count_halfplanes`
- `fast::count_2cnf`

## 二次無理数を含む一次式

`sqrt_expr(D)` で平方根を含む係数を指定できる。

```cpp
using namespace lattice;
auto x = X(), y = Y();
auto a = sqrt_expr(2);
auto p = (a + 1)*x + (2 - a)*y <= 3*a + 4;
auto q = y > sqrt_expr(3)*x;
auto n = count_points(
    p && q, {-1000, 1000, -1000, 1000}
);

auto f = ((2*x + 3)*sqrt_expr(5) + 3*x - 2) / 7;
auto z = floor_sum(-100, 101, f);
```

### 使える式

- `sqrt_expr(D)` は非負整数 $D$ の正確な平方根を表す。<br>
  完全平方数は整数に簡約する。
- `isqrt(D)` は平方根の床を整数で返す。
- 同じ二次体に属する √8 と √2 は、1つの式に書ける。<br>
  √2 と √3 は別々の比較に分け、論理演算で組み合わせる。
- `floor_sum(l,r,expr)` の変数には `X()` を使う。<br>
  分母は定数に限り、定義域に穴がある式には使えない。

独立な根号を1つの算術式に混ぜると `std::invalid_argument`。<br>
無理数を含む分子が展開後に一次を超える場合も同じ。<br>
負の数の平方根を指定すると `std::domain_error`。

### 有理数への変換

比較式を $P(x,y)+Q(x,y)\sqrt D\leq 0$ とする。<br>
$P,Q$ は整数係数の一次式で、$H=\max |Q|$ は箱の四隅で求まる。

1. 連分数の隣接する近似分数の行列式は ±1 になる。
2. 分母が初めて $H$ を超える中間近似分数を選ぶ。
3. この分数と $\sqrt D$ の間に、分母が $H$ 以下の有理数はない。<br>
   選んだ分数自体も、分母が $H$ 以下の有理数とは一致しない。

したがって全格子点で $-P/Q$ との大小関係が保たれる。<br>
$Q=0$ の点では $P$ だけで判定できる。

変換は箱ごとに行うため、異なる `Box` に同じ `Region` を使える。<br>
整数平方根を計算した後の処理は $O(\log H)$ ステップ。

例えば `sqrt_floor_sum(1, N+1, A)` では H = N となる。
N が正で A が非平方なら、最後の分母は N を初めて超える中間近似分数のもので、高々 2N。
A が完全平方なら分母は 1 で済む。
そのため、変換後の一次床関数和まで含めて、整数平方根 1 回と
$O(\log N)$ 回の整数演算で計算できる。

単独の `v*y*y <= u*x*x`（$u,v>0$）も、<br>
各軸の符号が決まる箱なら一次式に変換する。

## 使い方

```cpp
#include <iostream>
#include "fast/geometry/lattice.hpp"

int main() {
    using namespace lattice;
    const auto x = X(), y = Y();
    const auto disk = sq(x) + sq(y) <= 25;
    const auto hole = sq(x - 1) + 4*sq(y) <= 4;
    const auto region = disk && !hole;

    const Box box{-5, 5, -5, 5};
    const Z n = count_points(region, box);
    const auto s = sum_points(region, box);
    std::cout << str(n) << ' '
              << str(s.sum_x) << ' '
              << str(s.sum_y) << '\n';
}
```

### 式と論理演算

- `X()`、`Y()` に整数定数との四則演算、`sq(t)`、`pow(t,n)` を使える。
- 有理定数は `rat(p,q)` で表す。<br>
  `1/2` は C++ の整数除算で 0 になるので、`rat(1,2)` と書く。
- 比較演算は `< <= > >= == !=`。<br>
  `&&`（積）、`||`（和）、`!`（補集合）、`^`（対称差）で合成できる。<br>
  式の構築時には短絡評価を行わず、両辺を使う。

分母が 0 の点では、**その比較条件が偽**になる。<br>
否定すると真になるため、次の2つは `x = 0` で異なる。

```cpp
auto p = !(y <= 1/x);  // x = 0 で真
auto q = y > 1/x;      // x = 0 で偽
```

### 領域の宣言例

```cpp
const auto ellipse = 4*sq(x) + 9*sq(y) <= 36;
const auto parabola = y >= sq(x - 2) - 3;
const auto hyperbola = sq(y) - sq(x) >= 1;
const auto rational =
    (x != 1) && (y <= (x + 2) / (x - 1));
const auto linear2 =
    (y <= 2*x + 1 || x < 0) &&
    (y >= x || !(y <= 0));
const auto region =
    (ellipse && !parabola) ||
    (hyperbola && rational);
```

## 計算方法と使い分け

### 半平面と 2-CNF

単一の半平面は箱との交差を直接計算する。<br>
点数だけの一次床関数和では、中間値の上限から演算幅を選ぶ。<br>
64・128 ビットの反復法で収まらない場合は、より広い整数を使う。

- **半平面の共通部分**<br>
  $N$ 個の条件を $O(N\log N)$ でソートし、上下の直線包絡線を作る。<br>
  包絡線の切り替わりごとに整数二分探索と床関数和を使う。
- **一次式の 2-CNF**<br>
  直線の上下関係が変わる位置をイベントとして処理する。<br>
  直線の組を列挙するため、イベント数は最大 $O(N^2)$。<br>
  別途、交点探索・ソート・各区間の床関数和が必要になる。

`count_halfplanes` は半平面の共通部分に使う。<br>
`count_2cnf` は各節が1〜2リテラルの 2-CNF や、単純な和集合に使う。<br>
任意の論理式を 2-CNF に変換する機能はない。対象外の構文は例外になる。

### 曲線と列走査

円・楕円・放物線・双曲線では、比較を整数多項式に直す。<br>
根の上下関係が変わらない区間をまとめて走査する。<br>
処理時間は境界の本数・次数・交点数と、各区間の分割数に依存する。

- 円や軸に平行な楕円の中心が整数座標で、箱の中心と一致する場合、<br>
  第一象限に当たる部分と軸上を数え、残りの3象限には対称性を使う。
- 曲線の近似帯の両端は、線形合同式の余りが帯の幅未満になる<br>
  最初の位置を、Euclid 型の再帰で両方向から求める。

曲線処理の対象外の式では、列ごとに符号の変化を探す。<br>
式のサイズと次数が一定でも、走査方向の列数に比例する。<br>
列内の全格子点を列挙する必要はない。

### 計算方法の指定

| 第3引数 | 動作 |
| --- | --- |
| `Engine::automatic` | 自動選択（既定） |
| `Engine::curves` | 曲線処理。対象外の形は例外 |
| `Engine::columns` | 列ごとに処理。比較検証にも使える |

曲線処理では、各比較を展開した後に次のいずれかを満たす必要がある。

- 全次数が 2 以下。
- 掃引軸に直交する変数について一次以下。

必要に応じて x 軸と y 軸を交換する。<br>
有理式では分母の符号も条件に含め、展開後の形で判定する。

## 一般の凸・凹関数

`below(shape, floor_k, diff)` は `y <= f(x)` を表す。<br>
区間全体で凸または凹と分かっている関数について、<br>
次の2つの値を正確に計算するコールバックを渡す。

- `floor_k(x,k)` は正整数 $k$ に対する $\lfloor k f(x)\rfloor$。
- `diff(x,y,dy)` は $f(y)-f(x)-dy$ の符号（−1・0・1）。<br>
  ここでの `x` と `y` はともに関数の引数。

```cpp
// f(x) = (x^2 + 1)/3
const auto f = [](ll x) { return Z(x)*x + 1; };
const auto region = below(
    Shape::convex,
    [f](ll x, Z k) {
        return floor_div(k*f(x), 3);
    },
    [f](ll x, ll y, Z dy) {
        return sign(f(y) - f(x) - 3*dy);
    }
);
const auto n = count_points(
    region, {-100, 100, 0, 100}
);
```

単独のコールバック条件やその否定は曲線としてまとめて処理できる。<br>
他の条件と混ぜると通常は列走査になる。<br>
任意の凸関数で、座標幅に対する劣線形時間を保証するわけではない。

## 整数範囲・ビルド

GCC / Clang の C++20 で使える。AVX2 は不要。<br>
`daily/` や他のライブラリヘッダーには依存しない。

### 座標

座標は `long long`。空の `Box` の点数は 0。<br>
空でない場合は次の制約がある。

- x と y の上端には `LLONG_MAX` を指定できない。
- y の下端には `LLONG_MIN` を指定できない。
- 各軸の格子点数は `LLONG_MAX` 以下。

### 計算用の整数型

既定の `Z` は通常、符号付き 128 ビットで演算する。<br>
収まらない演算や大きな値だけを符号付き 256 ビットで処理する。<br>
値が小さくなれば、再び 128 ビットの演算に戻る。

式の構築時から自動で切り替わり、結果も 256 ビットのまま出力できる。

- 値の範囲は $[-2^{255},2^{255}-1]$。
- 中間値が範囲を超えると `std::overflow_error`。
- `Z` 自体のゼロ除算は `std::domain_error`。
- 長い積は `Z(a)*b*c` と書き、組み込み型での先行オーバーフローを避ける。

さらに大きい中間値を扱う場合は、次の順で Boost.Multiprecision を有効にする。

```cpp
#define EEZ_LATTICE_BIGINT
#include "fast/geometry/lattice.hpp"
```

複数の翻訳単位で使う場合は定義をそろえる。<br>
出力の `str(z)` はどちらのモードでも同じ。
