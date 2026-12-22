---
title: 二部多重グラフの最小辺彩色
documentation_of: ../../daily/graph/BipartiteEdgeColoring.hpp
---

無向二部多重グラフに対し、端点を共有する辺を異なる色に塗るための最小色数と彩色を求める。
最大次数を $\Delta$ とすると、最小色数は $\Delta$。平行辺同士も異なる色になる。

## API

`eez::daily::color_bipartite_edges(left, right, edges)` を呼び出します。
`edges` は端点対の `std::span<const std::pair<int,int>>` で、左右の頂点番号はそれぞれ 0-index です。

- 戻り値の `colors` は色数、`edge_colors[i]` は入力順で第 i 辺の色（0以上 `colors` 未満）です。
- 辺のないグラフは色数0で、色列も空です。非連結や孤立点にも対応します。
- 負の頂点数は `std::invalid_argument`、端点が範囲外なら `std::out_of_range` です。
  圧縮・補完後のグラフを含む内部の添字上限を超えれば `std::length_error` です。

```cpp
#include "daily/graph/BipartiteEdgeColoring.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::pair<int, int>> edges{ {0, 0}, {0, 0}, {1, 1} };
    const auto c = eez::daily::color_bipartite_edges(2, 2, edges);
    assert(c.colors == 2 && c.edge_colors[0] != c.edge_colors[1]);
}
```

## アルゴリズムと計算量

各側で次数の和が Δ を超えないように頂点をまとめ、不足次数を追加辺で補って Δ 正則二部グラフを作ります。
頂点をまとめても元の頂点で隣接していた辺は同じまとめ先で隣接するため、彩色の妥当性が保たれます。
まとめた片側の頂点数を K とすると、隣接する確定済みグループの次数和は Δ を超えるため、
補完後の辺数 KΔ は元の辺数 m の3倍以下です。

奇数次数では完全マッチングを1色として抜きます。残った偶数次数のグラフでは各頂点で辺を対にし、
対をたどる偶閉路ごとに辺を交互に2群へ分けます。両群は次数が半分の正則グラフなので、再帰して彩色します。
完全マッチングは `daily/graph/BipartiteMatchingAnalysis.hpp` の Hopcroft–Karp 法を使います。
左右の頂点数を $L,R$、入力辺数を $M$、補完後の片側の頂点数を $K$ とする。
時間 $O(L+R+M\sqrt K\log\Delta)$（$\Delta\ge2$）、領域 $O(L+R+M)$。
$\Delta=0$ なら頂点数の符号だけを検査して空の結果を返すため、時間・領域はどちらも $O(1)$。$\Delta=1$ では $O(L+R+M)$ 時間で各辺の色を出力する。

検証：[Edge Coloring of Bipartite Graph](https://judge.yosupo.jp/problem/bipartite_edge_coloring)。
