---
title: 根と端点集合を選べる有向シュタイナー木
documentation_of: //daily/graph/SteinerIndex.hpp
---

非負重み付き有向グラフで、指定した根から指定した端点すべてに到達する最小重みの木を求めます。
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
  到達不能は `std::nullopt`。マスクが0なら、重み0で空の辺列です。
  辺は根から辿る順に返し、各頂点は最初に到達した辺だけを残します。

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

頂点 n、弧 m、端点候補 k に対し、前処理は
`O(n*3^k + 2^k*(n+m) log(n+m+1))` 時間、`O(n*2^k+m)` メモリです。
重みの照会は O(1)、復元は最悪 O(n·2^k+m) 時間・作業メモリです。

検証：[Minimum Steiner Tree](https://judge.yosupo.jp/problem/minimum_steiner_tree)（無向辺を両方向に登録）。
有向グラフの全根・全端点集合は、別の辺部分集合オラクルで検証します。
