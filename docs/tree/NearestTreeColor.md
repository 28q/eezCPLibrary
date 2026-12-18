---
title: 森の指定色への最近傍 (NearestTreeColor)
documentation_of: ../../daily/tree/NearestTreeColor.hpp
---

頂点に色が付いた無向森が与えられる。各クエリの頂点から、指定色を持つ最も近い頂点と距離を求める。

## 問題例

指定カテゴリに属する最寄りの施設を探す。自分と同じ色なら、自分を除いた最寄りの施設も求められる。

## API

- `NearestTreeColor<Color>(colors, edges)`: 頂点色と無重みの森の辺を受け取る。色型は全順序を持つ型で、既定は `int`。
- `nearest(v, color, excluded = nullopt)`: `NearestTreeColorMatch{vertex,distance}`。等距離なら頂点 ID 最小。
- `excluded` に一頂点を指定して候補から除く。到達可能な候補がなければ `nullopt`。色の更新なし。

## 計算量

構築 $O(N\log^2(N+2))$、クエリ $O(\log^2(N+2))$、領域 $O(N\log(N+2))$。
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
