---
title: 二部補グラフの最大マッチング
documentation_of: ../../daily/graph/complement_bipartite_matching.hpp
---

「組めない」左右の組だけを入力し、それ以外の全ての組を辺とみなす。
許可辺を明示せず、マッチングの最大サイズと実際のペアを求める。

## API

- `complement_bipartite_matching(l, r, forbidden)`：左 $l$ 頂点、右 $r$ 頂点。
  `forbidden` は禁止する端点の組の `std::vector<std::pair<int,int>>`。
  番号は左右それぞれ 0 始まり。重複は無視する。
- 戻り値の `size` が最大サイズ。`left[u]` と `right[v]` が
  反対側の相手の番号。未マッチの頂点では `-1`。
- 頂点数 0 の側があってもよい。負の頂点数は `std::invalid_argument`、
  範囲外の端点は `std::out_of_range`。

```cpp
#include "daily/graph/complement_bipartite_matching.hpp"

int main() {
    using eez::daily::complement_bipartite_matching;
    auto m = complement_bipartite_matching(2, 2, { {0, 0}, {1, 1} });
    return m.size == 2 && m.left[0] == 1 && m.left[1] == 0 ? 0 : 1;
}
```

### 原理と計算量

Hopcroft–Karp 法を使う。フェーズ中はマッチングを固定する。
BFS では未発見の右頂点を昇順のリストで管理し、禁止先と突き合わせて
許可する頂点だけを発見・削除する。最短増加路の層に分けてから、
DFS で使い終えた右頂点を再利用せず、頂点素な増加路を集めて一度に反映する。

禁止組の入力数を $F$、総頂点数を $V=l+r$ とする。
整列に $O(F\log(F+1))$、各フェーズに $O(V+F)$。
全体で $O((V+F)\sqrt{V}+F\log(F+1))$、空間は $O(V+F)$。
