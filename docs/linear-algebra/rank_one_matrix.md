---
title: ランク 1 更新付き行列の階数・行列式・連立方程式
documentation_of: ../../fast/linear-algebra/RankOneMatrix.hpp
---

体上の固定サイズの正方行列に対し、点加算や `A += u v^T` を繰り返しながら、
階数と行列式を取得します。行列が特異になっても更新を続けられ、
連立方程式の解や零空間の非零ベクトルも求められます。

## API

ヘッダー: `fast/linear-algebra/RankOneMatrix.hpp`
型: `eez::fast::RankOneMatrix<F>`

- `RankOneMatrix<F>(n)`: n×n の零行列を作ります。
- `RankOneMatrix<F>(A)`: 一般の正方行列 `Matrix = std::vector<Row>` から構築します。
  `Row = std::vector<F>` です。0×0 の行列式は 1 です。
- `add(i,j,delta)`: 0 始まりの成分 `A[i][j]` に `delta` を加えます。
- `add_outer(u,v)`: `A += u v^T`。u、v は長さ n の `Row` です。
- `rank() -> int` / `determinant() -> F`: 現在の階数と行列式です。
- `solve(b) -> std::optional<Row>`: 方程式 `Ax=b` の解を 1 個返します。
  特異でも解があれば返します。解がなければ `nullopt` です。
- `kernel_vector() -> std::optional<Row>`: `Ax=0` を満たす非零ベクトルを 1 個返します。
  正則なら `nullopt` です。
- `inverse_entry(i,j) -> std::optional<F>`: 逆行列の 1 成分を返します。
  特異なら `nullopt` です。

`F` は可換な体の型で、`F(0)`、`F(1)`、厳密な `==`、加算・減算・乗算、
非零元に対する `.inv()` に対応する必要があります。標数 2 の体も使えます。
`bool`、合成数を法にする整数環、浮動小数点で代用する型は対象外です。
演算結果が正確で、更新中の演算や値のコピー・代入が例外を投げないことを前提にします。
範囲外の添字は `std::out_of_range`、負の大きさ・行列やベクトルの次元違いは
`std::invalid_argument`、内部添字に収まらない次元は `std::length_error` です。

## 使用例

```cpp
#include "fast/linear-algebra/RankOneMatrix.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>

int main() {
    using F = eez::daily::ntt998::mint;
    using M = eez::fast::RankOneMatrix<F>;
    M a(2);
    a.add(0, 0, F(1));
    a.add(1, 1, F(3));
    assert(a.determinant() == F(3));

    a.add_outer({F(1), F(1)}, {F(0), F(-3)});
    assert(a.rank() == 1 && a.kernel_vector());
    assert(a.solve({F(2), F(0)}) && !a.solve({F(2), F(1)}));

    a.add(1, 1, F(3));
    assert(a.rank() == 2 && a.inverse_entry(0, 1) == F(1));
}
```

## 仕組みと計算量

可逆な変換行列 L、R を使い、`L A R^T = diag(I_r,0)` を保ちます。
`1/(det(L)det(R))` も別に更新するので、正則時はこの値が行列式になります。
更新ベクトルを `x=Lu`、`y=Rv` に移し、正規形に `xy^T` を加えます。

- x または y の零ブロック側に非零成分があれば、その成分をピボットにして
  追加分を分離します。両方に非零成分がある場合は階数が 1 上がります。
- どちらも恒等ブロック側だけなら、`d=1+y^T x` を調べます。
  `d != 0` なら左から `I−xy^T/d` を掛けて恒等ブロックを戻します。
  `d == 0` なら左右を相似に変形して x を単位ベクトルに移し、
  該当行を消去して階数を 1 下げます。

解は `L b` を作り零ブロックの条件を調べ、成立するなら `R^T` で元の座標に戻して得ます。
逆行列の 1 成分は、正則時に `A^{-1} = R^T L` の内積を 1 つ求めます。

| 操作 | 体の演算回数 |
| --- | --- |
| 零行列から構築 | `O(n²)` |
| 一般の行列から構築 | `O(n³)` |
| 点加算・外積加算・連立方程式 | `O(n²)` |
| 非零核ベクトル・逆行列の 1 成分 | `O(n)` |
| 階数・行列式 | `O(1)` |

保持領域は `O(n²)` です。
[Library Checker: Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det)
のアダプターは構築直後の行列式だけを検証します。
更新、階数、連立方程式、零空間、逆行列は別の比較テストで検証します。

## ローカル計測

剰余 998244353、Linux 上の GCC C++20 `-O3 -mno-avx -mno-avx2`、
3 回の中央値です。

| 条件 | 更新＋行列式 | 比較 |
| --- | ---: | --- |
| n=128、無作為な外積更新 400 回 | 約 0.106 秒 | 毎回消去し直す方法は約 1.918 秒、事前構築は約 0.012 秒 |
| n=384、無作為な点更新 500 回 | 約 0.699 秒 | ピーク RSS 約 4.75 MiB |
| n=384、行の消去と復元を交互に 500 回 | 約 0.500 秒 | ピーク RSS 約 4.75 MiB |

実測は入力や体の演算コストに依存します。
