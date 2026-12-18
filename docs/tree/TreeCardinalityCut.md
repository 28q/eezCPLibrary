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
- `TreeCardinalityCut{weight,selected,crossing_edges}` は最適値、選んだ頂点 ID、その境界をまたぐ入力辺 ID を返す。頂点 ID・辺 ID は 0 始まりで、どちらの列も昇順。
- $0\leq K\leq N$。$K=0,N$ なら境界費用は 0 だが、辺の端点や森の条件は検査する。
- 絶対値の総和は `int64_t` に収まること。最小の符号付き64ビット値単体でも違反になる。複数解の中で辞書順最小は保証しない。

## 計算量

時間 $O(N(S+1)^2)$、領域 $O(N(S+1))$。
$N$ は頂点数、$S=\min(K,N-K)$。大きい方の組を求める場合も、内部では小さい方を求めて補集合を返す。一般に大きな $S$ には向かない。 C++20、AVX2 不要です。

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
