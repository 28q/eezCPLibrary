---
title: 二部最大マッチングの必須辺・任意辺・不使用辺 (BipartiteMatchingAnalysis)
documentation_of: ../../daily/graph/BipartiteMatchingAnalysis.hpp
---

二部多重グラフに対し、最大マッチングを一つ求める。
各入力辺を、すべての最大解に含まれる辺、一部だけに含まれる辺、どの最大解にも含まれない辺に分類する。

```cpp
#include "daily/graph/BipartiteMatchingAnalysis.hpp"

int main() {
    using namespace eez::daily;
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 0);
    edges.emplace_back(0, 0);
    edges.emplace_back(1, 1);
    auto a = analyze_bipartite_matching(2, 2, edges);
    return a.matching.size() != 2 || a.status[0] != MatchingEdge::optional
        || a.status[1] != MatchingEdge::optional || a.status[2] != MatchingEdge::forced;
}
```

## API

`eez::daily::analyze_bipartite_matching(int nl, int nr, std::span<const std::pair<int,int>> edges)`
は `BipartiteMatchingAnalysis` を返します。
辺の端点は左・右それぞれ 0 始まりです。
辺 ID は入力 `edges` の添字とし、平行辺も区別します。
左右どちらかが空で辺もなければ、両方の結果配列は空。負の頂点数は std::invalid_argument、
範囲外の端点は `std::out_of_range`。左右の頂点数の合計が `INT_MAX - 2` を超えるか、入力辺数が `INT_MAX` を超えると `std::length_error`。

- `matching`: 一つの最大マッチングに含まれる辺 ID を、左端頂点の ID 順に並べた列です。
- `status[id]`: すべての最大マッチングに含まれる辺は `MatchingEdge::forced`、
  含む解と含まない解が両方あれば `MatchingEdge::optional`、
  どの最大マッチングにも含まれなければ `MatchingEdge::never` です。

Hopcroft–Karp 法のあと、始点・終点も含めた単位容量ネットワークの
残余グラフで強連結成分を求めます。別の最大解との差は循環なので、
辺の状態を変えられることと、対応する残余辺が有向閉路にあることが同値です。
始点と終点を残すことで、どの頂点が未マッチになるかの交換も扱えます。

左右の頂点数の合計を $N$、入力辺数を $M$ とすると、時間 $O((N+M)\sqrt N)$、
領域 $O(N+M)$。空グラフでは補助の始点・終点だけなので時間・領域とも定数。
マッチング・強連結成分とも反復処理です。C++20・SIMD 不要です。
