---
title: 順序を保つ森の全方位木 DP
documentation_of: ../../daily/tree/RerootMessages.hpp
---

無向森と、結合・送信・答えの規則に対して、各辺を両方向に流れるメッセージと、各頂点の集約結果を求める。
各頂点の集約順は、入力した辺の添字の昇順です。根を変えても順序を回転しないので、
連結文字列や写像合成のような非可換な結合を扱えます。

## API

`eez::daily::reroot_messages(n, edges, identity, combine, send, finish)` を呼び出します。
`edges` は 0-index の端点対の `std::span<const std::pair<int,int>>` です。
空の森・孤立点・非連結を扱えます。範囲外の端点は `std::out_of_range`、
負の頂点数や閉路を含む入力（自己ループ・平行辺を含む）は `std::invalid_argument`。森として辺数が多すぎる場合は端点より先に拒否する。

- `combine(left, right)`：コピー構築・代入が可能なモノイド値 M を順に結合する。結合律と単位元だけを仮定します。
- `send(edge_id, from, to, acc_without_to)`：from に届くメッセージのうち、
  to から来た1本だけを除いて集約した値から、from→to のメッセージ M を作ります。
- `finish(v, acc_all)`：v に届く全メッセージを集約した値から、頂点 v の答えを作ります。
  戻り型は M と異なってもよい。結果の型は戻り値を値型にしたもので、参照を返す場合も結果にはその値を保存する。孤立点に渡す値は単位元。
- 結果の `vertices[v]` に各頂点の答え、`messages[i][0]` に入力辺 i の左端→右端、
  `messages[i][1]` に右端→左端のメッセージが入ります。

コールバックに渡すモノイド値は読み取り専用。内部の一時値を参照することがあるため、呼び出し後まで参照を保持しない。`finish` は頂点番号の昇順に呼ぶが、`send` の呼び出し順を答えの計算に使わない。逆元やデフォルト構築は不要です。

```cpp
#include "daily/tree/RerootMessages.hpp"
#include <cassert>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 2} };
    const auto result = eez::daily::reroot_messages(4, edges, 0, std::plus<>(),
        [](std::size_t, int, int, int others) { return others + 1; },
        [](int, int others) { return others + 1; });
    assert((result.vertices == std::vector<int>{3, 3, 3, 1}));
    assert(result.messages[0][0] == 1 && result.messages[0][1] == 2);
}
```

## 計算量

まず子から親への値を計算し、次に親から子への値を計算します。
各頂点で前からの累積と後ろからの累積を保つため、送り先の辺を除いても元の順序を維持できます。
時間・領域は $O(N+M)$（頂点数 $N$、辺数 $M$、値のコピーと各コールバックを 1 回 $O(1)$ とした場合）。
`send` は辺ごとに2回、`finish` は頂点ごとに1回だけ呼び出します。探索に再帰は不要です。

検証：[Tree Path Composite Sum](https://judge.yosupo.jp/problem/tree_path_composite_sum)。
非可換な順序・両方向の出力は別の小規模オラクルで検証します。
