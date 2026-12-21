---
title: グリッドのユークリッド距離変換
documentation_of: ../../daily/geometry/GridDistanceTransform.hpp
---

真のマスを印とする長方形グリッドに対して、各マスの最近接の印と平方ユークリッド距離を求める。

## API

- `eez::daily::grid_euclidean_distance_transform(feature)`：入力と同じ行数・列数の二次元配列。行・列は0始まりで、候補印 $(u,v)$ と照会マス $(i,j)$ の距離は $(i-u)^2+(j-v)^2$ で比較する。
  各要素は `{distance_squared, row, column}`、同距離なら行・列の辞書順で最小の印の座標。印の位置自身では距離0。
  印が一つもなければ三つの値が全て `-1`。

`feature` は `vector<vector<bool>>`、`true` が印。通行可否や障害物は表さない。行長が異なれば `invalid_argument`、縦横のどちらかが $10^9$ を超えれば `length_error`。空グリッドや列幅0でも入力形状を保つ。座標と平方距離は `int64_t`。

時間 $O(HW)$、出力を除く追加領域は $O(H)$。列幅 $0$ なら行の検査と空の出力行を用意する時間は $O(H)$。
各行で水平最近点を計算し、各列で二次関数の下包絡線を構築して垂直方向を加える。

## 使用例

~~~cpp
#include "daily/geometry/GridDistanceTransform.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<bool>> a{ {true, false, true}};
    const auto result = grid_euclidean_distance_transform(a);
    assert(result[0][1].distance_squared == 1 && result[0][1].column == 0);
}
~~~
