---
title: 森上の個数制約付き二分割 (TreeCardinalityCut)
documentation_of: ../../daily/tree/TreeCardinalityCut.hpp
---

重み付き無向森と整数 $K$ が与えられる。ちょうど $K$ 頂点を選び、選んだ頂点と残りの間を結ぶ辺の重みの和を最小化または最大化する。

## 問題例

人数を指定して木状のネットワークを二組に分け、組をまたぐリンクの重みを最適化する。各組の連結性は要求しない。

## API

- `tree_cardinality_cut(n,edges,k,objective)`: `TreeCutEdge{u,v,weight}` と選択数を渡す。
- `TreeCutObjective::Minimize` が既定。`Maximize` も指定できる。負の辺重みを許す。
- `TreeCardinalityCut{weight,selected,crossing_edges}` は最適値、選んだ頂点 ID、その境界をまたぐ入力辺 ID を返す。
- $0\leq K\leq N$。辺重みの絶対値の総和は `int64_t` に収まること。分割後の連結性は問わない。

## 計算量

時間 $O(N(S+1)^2)$、領域 $O(N(S+1))$。
$N$ は頂点数、$S=\min(K,N-K)$。少数選択向けで、一般に大きな $S$ には向きません。 C++20、AVX2 不要です。

各部分木について根を選ぶかどうかと選択数を状態にして、子を一つずつ結合する木ナップサック DP。

```cpp
#include "daily/tree/TreeCardinalityCut.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TreeCutEdge> edges{ {0, 1, 4}, {1, 2, -2} };
    const auto cut = tree_cardinality_cut(3, edges, 1);
    assert(cut.weight == -2 && cut.selected == std::vector<int>{2});
}
```
