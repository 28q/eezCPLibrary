---
title: 森のラベル付き端点を分離する最小辺カット (TreeTerminalMulticut)
documentation_of: ../../daily/tree/TreeTerminalMulticut.hpp
---

森、各辺の削除費用、一部の頂点のラベルが与えられる。異なるラベルの頂点が同じ連結成分に残らないように、削除費用の総和が最小の辺集合を求める。

## 問題例

色付きと未着色の頂点が混在する木から辺を取り除き、各連結成分に高々 1 種類の色が残るようにする。同じ色の頂点は分かれてもよい。

## API

- `minimum_tree_terminal_multicut(labels, edges)`: `labels[v] == -1` は未指定、非負整数は端点ラベル。辺の費用は非負。
- `TerminalMulticut::cost` は最小費用、`removed_edges` は削除する辺の入力添字。列の並びは添字順とは限りません。複数の最適解があれば一つ返す。
- 異なるラベルのみ分離する。同じラベルを接続する必要はなく、孤立頂点や端点のない連結成分も許す。
- 入力は無向森。閉路や `-1` 未満のラベルは `std::invalid_argument`。全辺費用の合計が `LLONG_MAX - 1` を超えると `std::overflow_error`（切る必要がない辺も含む）。

## 計算量

時間 $O(NK)$、領域 $O(NK)$。
$N$ は頂点数、$K$ はラベル種類数と 1 の最大値。任意のラベル間コストを扱うのではなく、辺の削除費用だけを持つ場合に特化しています。 C++20、AVX2 不要です。

各部分木で根を含む成分のラベルごとの最小費用を求める。子ごとに、根のラベルを揃えて辺を残すか、辺を切って子側のラベルを自由に選ぶかを比較する。

```cpp
#include "daily/tree/TreeTerminalMulticut.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> labels{-1, 0, 1, 1};
        const std::vector<TerminalMulticutEdge> edges{ {0,1,6}, {0,2,4}, {0,3,4} };
        const auto a = minimum_tree_terminal_multicut(labels,edges);
        assert(a.cost == 6 && a.removed_edges == std::vector<std::size_t>{0});
}
```
