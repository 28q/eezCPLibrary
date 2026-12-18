---
title: 森のリスト辺彩色 (ForestListEdgeColoring)
documentation_of: ../../daily/tree/ForestListEdgeColoring.hpp
---

無向森と各辺で使える色のリストが与えられる。同じ頂点に接する辺の色がすべて異なるように、各辺の色を求める。

## 問題例

木状の配線で各区間が使える周波数が異なるとき、同じ中継点に集まる配線の周波数が重ならないように割り当てる。

## API

- `color_forest_edges_from_lists(n,edges,allowed)`。辺は端点の組、`allowed[i]` は入力辺 $i$ に使える符号付き 64 ビットの色 ID。
- 成功時は入力辺順の色列、どの割当も条件を満たさないときは `nullopt`。辺が 0 本なら成功した空列（孤立頂点は色を消費しない）。各連結成分は独立なので、別成分で同じ色を使える。
  リストから制約を満たす一例を返し、使用色数や色列の辞書順を最小化するわけではない。
- リスト中の重複は無視する。空リストを持つ辺は彩色不可。固定色は要素一つのリストで表す。
- 入力は森に限る。自己ループ・平行辺・閉路やリスト件数の不一致は std::invalid_argument。範囲外端点は std::out_of_range。
  これらは、正しい森とリストに有効な彩色が存在しない場合とは区別する。局所マッチングの左右を合わせた頂点数・候補辺数に `int` の上限があり、超過を検出すると `std::length_error`。

## 計算量

時間 $O((N+L)(\log(L+2)+\sqrt{D+1}))$、領域 $O(N+L)$。
$N$ は頂点数、$L$ は全候補リストの要素数の合計、$D$ は一つの局所マッチングの左右頂点数の最大合計とする。$N=L=0$ では時間・領域とも定数。子辺すべてをマッチさせた後、使わない色から交互路で到達できる色は、交互路を反転して未使用にできます。親辺の色が決まったら、それを除外して局所マッチングを再計算し、割当を復元します。 C++20、AVX2 不要です。

各頂点で子辺を色へ割り当てる二部マッチングを解く。未使用色からの交互路で、親辺に譲れる色を一度の走査で求める。

```cpp
#include "daily/tree/ForestListEdgeColoring.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2} };
    const std::vector<std::vector<std::int64_t>> allowed{ {2, 3}, {2} };
    const auto colors = color_forest_edges_from_lists(3, edges, allowed);
    assert((colors == std::vector<std::int64_t>{3, 2}));
}
```
