---
title: 区間グラフの最小彩色 (IntervalGraphColoring)
documentation_of: ../../daily/graph/IntervalGraphColoring.hpp
---

区間が複数与えられる。重なる区間を別の色に分けるのに必要な最小の色数と、各区間の色を求める。

## 問題例

会議の開始・終了時刻から、同時に使う会議が一室に重ならないように最小数の部屋を割り当てる。

## API

- `color_interval_graph(intervals, mode)`: 各区間は `ColorInterval{left,right}`。符号付き 64 ビット座標で `left <= right`。逆順の端点は std::invalid_argument。
- `mode` は既定の `IntervalOverlap::HalfOpen`（右端を含まない）か `Closed`（両端を含む）。
- `color_count` は最小色数、`color[i]` は区間 $i$ の0 始まりの色番号、`clique` は色数と同じサイズのグラフ上のクリークの入力 ID 列。
- `overlap_point` は `clique` の各区間が含む一点。入力が空、または全区間が半開の空区間なら `nullopt`。後者はグラフ上の1頂点クリークを返すが、共通する座標があるわけではない。`overlap_point` が存在する場合は、最大数の区間が重なる最小の座標で、`clique` はその点を含む全区間を入力順に並べたもの。
- 半開の空区間は孤立頂点とし、ほかのどの区間とも色を共有できる。非空の入力が空区間のみなら色数は 1。入力自体が空なら色数 0。閉区間 `[x,x]` は空ではなく、点 x を含む。端が等しい `[a,b]` と `[b,c]` は重なるが、半開の `[a,b)` と `[b,c)` は重ならない。座標の加減算はしないため、符号付き64ビットの両端も使える。

## 計算量

時間 $O(N\log N)$、領域 $O(N)$。

入力サイズが $1$ 以下なら定数時間・領域。
$N$ は入力区間数です。重なる区間対を列挙しません。 C++20、AVX2 不要です。

開始順に処理して使用が終わった色を再利用する。新しい色が必要な時点では、すべての使用中区間が新しい区間と同時に重なる。

```cpp
#include "daily/graph/IntervalGraphColoring.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ColorInterval> intervals{ {0, 3}, {3, 5}, {2, 4} };
    const auto result = color_interval_graph(intervals);
    assert(result.color_count == 2 && result.clique.size() == 2);
}
```
