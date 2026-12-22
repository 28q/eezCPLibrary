---
title: 根と端点集合を選べる有向シュタイナー木
documentation_of: ../../daily/graph/SteinerIndex.hpp
---

非負重み付き有向グラフで、指定した根から選んだ端点全てに到達する最小費用の根付き有向木を求める。端点候補外の頂点も中継に使える。
端点の候補が少ない場合に、全ての候補部分集合と全ての根について前処理を使い回せます。
無向辺は両方向の弧を登録してください。並行辺、自己ループ、重み0も扱います。

## API

- `SteinerIndex(n, arcs, terminals, max_states=4'000'000)`：0-index のグラフを構築します。
  各 `SteinerIndex::Arc{from,to,weight}` の重みは `uint64_t` です。
  `terminals` は重複しない頂点列で、入力の第 i 端点がマスクの第 i ビットに対応します。
  n·2^k が状態数予算を超えるか、マスクが `size_t` に収まらない場合は `std::length_error` です。
- `full_mask()`：登録した全端点のマスク。
- `cost(root, mask)`：最小重み合計（`__uint128_t`）。到達不能は `std::nullopt`。
- `tree(root, mask)`：最小重み `cost` と、入力の有向辺番号列 `edges` を持つ木。
  到達不能は `std::nullopt`。有効な根でマスクが 0 なら、重み 0 で空の辺列。
  根自身が唯一の選択端点の場合も、根は既に到達済みなので辺は不要。
  辺は根から到達する順の入力 ID。入力順や辞書順で最小の辺列は保証しない。平行辺は ID で区別し、各非根頂点の入辺は高々 1 本。
  各端点までの最短路を独立に返す API ではない。

空グラフや端点がないグラフも構築できるが、空グラフに有効な根はない。
有効範囲外の頂点・照会マスクには `std::out_of_range`、負の頂点数・重複端点には
`std::invalid_argument` を送出します。GCC / Clang の128ビット整数拡張を使います。

```cpp
#include "daily/graph/SteinerIndex.hpp"
#include <cassert>
#include <vector>

int main() {
    using eez::daily::SteinerIndex;
    const std::vector<SteinerIndex::Arc> arcs{ {0, 1, 1}, {1, 2, 2}, {1, 3, 2} };
    const std::vector<int> terminals{2, 3};
    const SteinerIndex index(4, arcs, terminals);
    const auto all = index.tree(0, index.full_mask());
    assert(all && all->cost == 5 && all->edges.size() == 3);
    assert(index.cost(1, 1) == 2);
    assert(!index.cost(2, index.full_mask()));
}
```

## アルゴリズムと計算量

各頂点で端点集合を2分割して部分解を足し、逆向きの辺を使う多始点 Dijkstra 法で
根から分岐までの経路を加えます。最適木は、最初の分岐点または途中の端点でこの形に分けられます。
復元時は保存した合流と経路をたどって有向辺を集め、その中から到達木を取ります。
非負重みなので辺を重複して数えたり閉路を残したりする必要はありません。

頂点数 $N$、弧数 $M$、端点候補数 $K$、$X=N+M$ に対し、前処理は $$O(N3^K+2^K X\log X)$$ 時間、$$O(N2^K+M)$$ 領域。$X=1$ のグラフ処理はマスクあたり定数時間。候補がない場合は非空マスクの前処理がなく、時間・領域とも $$O(X)$$（空グラフは定数）。重みの照会は $$O(1)$$。木の復元は最悪 $$O(N2^K+M)$$ 時間・作業領域。マスクが空、または到達不能なら作業配列を作らず定数時間で返る。

検証：[Minimum Steiner Tree](https://judge.yosupo.jp/problem/minimum_steiner_tree)（無向辺を両方向に登録）。
有向グラフの全根・全端点集合は、別の辺部分集合オラクルで検証します。
