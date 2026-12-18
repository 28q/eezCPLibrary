---
title: 多角形の単純性判定と交差辺
documentation_of: ../../daily/geometry/PolygonSimplicity.hpp
---

整数座標の点列を閉じた多角形の輪郭とみなし、単純かどうかを判定する。違反があれば、その種類と該当辺を求める。

## API

- `eez::daily::polygon_simplicity(points)`：`IntPoint` 列を受け取り、`kind` と `first,second` を返す。
  - `too_few_vertices`：頂点が3個未満。この判定を最初に行い、辺番号は有効でない。
  - `zero_edge`：長さ0の辺がある。最初の該当辺の番号を `first` と `second` の両方に返す。
  - `edge_conflict`：2辺の交差・接触・重なりが輪郭の条件に違反。`first,second` は最初の違反対を辞書順で返す。
  - `simple`：違反なし。辺番号は有効でない。
- 辺 $i$ は0始まりの入力添字 $i$ から次の頂点まで。最後の辺は先頭の頂点へ戻る。
- 隣り合う2辺は共通端点だけで接してよい。隣接しない辺の端点接触も違反とする。連続する共線頂点は辺が重ならなければよい。

座標は $[-10^9,10^9]$ とし、範囲は検査しない。末尾に始点を繰り返すと長さ0の辺になる。時計回り・反時計回りのどちらでもよい。全辺対の位置関係を調べ、時間 $O(N^2)$、追加領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/geometry/PolygonSimplicity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint bow[]{ {0, 0}, {2, 2}, {0, 2}, {2, 0}};
    const auto result = polygon_simplicity(bow);
    assert(result.kind == PolygonSimplicityKind::edge_conflict);
    assert(result.first == 0 && result.second == 2);
}
~~~
