---
title: 固定点集合への円板一括加算
documentation_of: ../../daily/geometry/DiskRangeAddPoints.hpp
---

## 問題

固定された整数点の列に対し、閉円板に含まれる全点に重みを加える操作と、指定した点または全点の累積値を求める操作を処理する。

## API

- `DiskRangeAddPoints(points, identity, op)`：`IntPoint` の列と可換モノイドを渡す。点の ID は 0-indexed の入力順。
  `op` は const で呼べる結合的・可換な演算、`identity` はその単位元。時間順に依存する更新には使えない。同座標の点も別 ID。
- `add_disk(center, radius_squared, weight)`：中心と**半径の二乗** $R^2$ を渡す。距離の二乗が $R^2$ 以下の点すべてに重みを加える。 $R^2$ は非負の符号付き64ビット整数。
- `value(id)`：1点の累積値。範囲外のIDは `std::out_of_range`。`values()`：全点の累積値を入力順に返す。初期値は全点で `identity`、点がなければ空。
- 点・中心の各座標は絶対値 $10^9$ 以下。座標判定は整数のみ。座標範囲外は `std::out_of_range`、負の半径二乗は `std::invalid_argument`。点集合が空でも更新引数を検査する。重みの演算・桁あふれの条件は `op` に従う。

~~~cpp
#include "daily/geometry/DiskRangeAddPoints.hpp"
#include <cassert>
#include <functional>
int main() {
    const eez::daily::IntPoint points[] = { {0,0}, {1,1}, {2,0} };
    eez::daily::DiskRangeAddPoints index(points, 0LL, std::plus<>{});
    index.add_disk({0,0}, 2, 5);
    index.add_disk({1,1}, 0, -2);
    assert(index.value(0) == 5 && index.value(1) == 3 && index.value(2) == 0);
}
~~~

## 計算量

演算 `op` を定数時間とする。点数 $N$ に対して構築は平均 $O(N\log N)$、領域 $O(N)$、1点の照会は $O(\log N)$、全点の照会は $O(N)$。

更新は k-d 木の外接箱を完全に含む部分木にまとめて適用し、交わらない部分木を省く。訪問節点数に比例し、1回の更新は最悪 $O(N)$。根の外接箱全体を含む場合や互いに交わらない場合は $O(1)$。
