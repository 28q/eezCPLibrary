---
title: 有界 2 変数整数線形計画 (BoundedILP2)
documentation_of: ../../fast/optimization/BoundedILP2.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- x,y の整数範囲、M 本の不等式 aᵢx+bᵢy≤cᵢ、目的係数 p,q が与えられます。

### 求めるもの

- 制約を満たす整数点のうち px+qy が最小の点と値を求めます。同値なら x、次に y が小さい点です。解がなければ空です。

## 制約（適用条件）

- 変数は 2 個、箱は閉じていて有限です。非線形の制約には使えません。
- 入力の座標・係数は符号付き 64 ビット、目的値は任意精度です。

## API

- ヘッダー: `fast/optimization/BoundedILP2.hpp`
- 名前空間: `eez::fast::ilp2`
- `Box{xl,xr,yl,yr}`: `xl <= x <= xr`、`yl <= y <= yr`。四辺を含みます。
- `Constraint{a,b,c}`: `a*x + b*y <= c` を表します。
- `minimize(box, constraints, px, py)`: 制約は `std::vector<Constraint>` です。
  戻り値は `std::optional<Solution>`。空の箱や実行可能な整数点がない場合は
  `std::nullopt`、それ以外では `Solution{x,y,value}` を返します。
  同じ最適値の中では x、次に y が最小の点を選びます。
  `px=py=0` にすると辞書順最小の実行可能点を取得できます。

入力の座標・係数・右辺、出力の x, y は符号付き 64 bit の `long long` です。
`LLONG_MIN` と `LLONG_MAX` を含む箱にも使えます。
内部演算と `value` は Boost.Multiprecision の任意精度整数 `Integer` です。
GCC / Clang の C++20 と Boost のヘッダーが必要です。追加のリンクは不要です。
等式を逆向きの不等式と組み合わせて表す場合、入力前の符号反転も
`long long` に収まることを確認してください。

## 使用例

容量 3、価格 4 の箱を最大 4 個、容量 2、価格 3 の箱を最大 8 個購入できます。
容量を 17 以上確保する最小費用を求めます。

```cpp
#include "fast/optimization/BoundedILP2.hpp"
#include <cassert>

int main() {
    using namespace eez::fast::ilp2;
    std::vector<Constraint> h;
    h.push_back({-3, -2, -17});
    auto ans = minimize(Box{0, 4, 0, 8}, h, 4, 3);
    assert(ans && ans->x == 3 && ans->y == 4 && ans->value == 24);
    assert(!minimize(Box{0, 2, 0, 3}, h, 4, 3));
}
```

## アルゴリズムと計算量

1. 目的係数を最大公約数で割ったものを p, q とします。
   両方が 0 なら、辞書順のため p=1, q=0 とします。
   拡張 Euclid で `p*u + q*v = 1` とし、
   `t = p*x + q*y`、`s = -v*x + u*y` に座標変換します。
   行列式が 1 なので、整数点と整数点が一対一に対応します。
2. 不等式と箱の四辺を、t の制限、および s と -s の上界に分けます。
   それぞれ上界の最小値を表す直線の包絡線 U(t), V(t) を作り、
   t が小さい順に、両方の直線が固定される区間を調べます。
3. 実数の範囲でも空の部分を除くと、列 t の整数点数は
   `floor(U(t)) + floor(V(t)) + 1` で、必ず非負です。
   区間の合計を床関数和で計算し、最初に合計が正になった区間だけで
   累積点数を二分探索します。各列の点の有無自体は単調とは限りません。
   上下の境界が全区間で一致する場合は、一次合同式を直接解きます。
4. 最初の実行可能な t を固定し、
   `x = u*t - q*s`、`y = v*t + p*s` から
   辞書順最小となる s の端点を選び、元の制約を再確認します。

制約数を m、入力の絶対値の最大値を U（最低 2）とし、多倍長整数の演算回数で数えます。
- ソートと包絡線の構築：`O(m log m)` 回の多倍長演算。
- 全区間の走査と最初の実行可能列の探索：`O(m log U + log² U)` 回の多倍長演算。
- 領域：`O(m)` 個の多倍長整数。実時間は整数のビット長に依存します。

## ローカル計測

GCC C++20、Boost 1.83、`-O3 -mno-avx -mno-avx2` での 3 回の中央値です。
両軸が ±10¹² の箱、63 bit 級の目的係数、10 万本の接線制約で約 0.15 秒、
同数の乱択制約で約 0.28 秒でした。入力の生成は含みません。
実行環境や係数、包絡線の形によって変わる値であり、実行時間の上限ではありません。
