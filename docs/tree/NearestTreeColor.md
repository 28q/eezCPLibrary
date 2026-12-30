---
title: 森の指定色への最近傍 (NearestTreeColor)
documentation_of: ../../daily/tree/NearestTreeColor.hpp
---

頂点に色が付いた無向森が与えられる。各クエリの頂点から、指定色を持つ最も近い頂点と距離を求める。

## 問題例

無重みの森の各色の頂点集合に対し、指定頂点から指定色の頂点への最小距離を求める。候補から一頂点を除外することもできる。

## API

- `NearestTreeColor<Color>(colors, edges)`: 頂点色と無重みの森の辺を受け取る。色型は整合する比較 `<` と等値比較を備える全順序の型で、既定は `int`。頂点番号は色配列の添字。頂点数は `INT_MAX` 以下で、超過は `std::length_error`。範囲外の辺端点は `std::out_of_range`。自己ループ・平行辺・閉路は `std::invalid_argument`。
- `nearest(v, color, excluded = nullopt)`: `NearestTreeColorMatch{vertex,distance}`。距離はパスの辺数。等距離なら頂点 ID 最小。
- 同じ連結成分だけを対象にする。色が一致すれば照会元自身も候補で距離 0。`excluded` は候補から除く 1 頂点で、照会元に限らない。
- 候補なしは `nullopt`。照会元と除外頂点は範囲内が必要で、別の連結成分にある除外頂点は有効だが結果に影響しない。
  範囲外の頂点は `std::out_of_range`。指定色がどこにもない場合も頂点番号を検査する。色と辺は固定で、空の森には有効な照会がない。

## 計算量

構築 $O(N\log^2 N)$、クエリ $O(\log^2 N)$、領域 $O(N\log N)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数、色のコピー・比較を定数時間とします。 C++20、AVX2 不要です。

重心ごとに、色別に距離・頂点 ID が小さい候補を二つ残す。始点の重心祖先をたどり、除外頂点を飛ばして各候補への距離を比較する。

```cpp
#include "daily/tree/NearestTreeColor.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> colors{5, 5, 2};
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2} };
    const NearestTreeColor<> index(colors, edges);
    assert(index.nearest(0, 5, 0)->vertex == 1);
}
```
