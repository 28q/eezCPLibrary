---
title: 辺を全て通るトレイルへの最小分解
documentation_of: ../../daily/graph/EulerTrailCover.hpp
---

有向・無向グラフに対して、各辺をちょうど一度使うようなトレイルへの分解を求める。
トレイルは辺が連続する列で、頂点の再訪は可。トレイルの本数が最小になる分解を返す。

## API

`eez::daily::minimum_euler_trail_cover(n, edges, graph)` を呼び出します。
`edges` は元の辺の `std::span<const std::pair<int,int>>`、頂点番号は 0-index です。
`graph` には `EulerGraph::directed` または `EulerGraph::undirected` を指定します。

戻り値は `std::vector<EulerTrail>` です。各要素は走査順の辺番号列 `edges` と、
その向きに沿う頂点列 `vertices` を持ちます。辺番号は入力時の $0$ 始まりの番号ですが、出力で昇順とは限りません。
どのトレイルも 1 辺以上を含む。頂点列は辺番号列より 1 要素長く、閉じたトレイルでは末尾に先頭が現れる。出力されたトレイルの並び順は規定しない。
自己ループ・並行辺・孤立点も扱います。辺のないグラフでは空の分解を返します。
頂点数が負なら `std::invalid_argument`、端点が範囲外なら `std::out_of_range` です。

```cpp
#include "daily/graph/EulerTrailCover.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {0, 2}, {1, 1} };
    const auto directed = minimum_euler_trail_cover(3, edges, EulerGraph::directed);
    const auto undirected = minimum_euler_trail_cover(3, edges, EulerGraph::undirected);
    assert(directed.size() == 2);
    assert(undirected.size() == 1 && undirected[0].edges.size() == 3);
}
```

## アルゴリズムと計算量

辺を持つ各成分の最小本数は、有向なら弱連結成分内の $\max(1,\sum_v\max(0,d^+(v)-d^-(v)))$、無向なら連結成分内の $\max(1,o/2)$（$o$ は奇数次数の頂点数）。孤立点は $0$ 本。全体の最小本数はこれらの和。

仮頂点を1つ加え、出入次数の差または次数の奇偶を補います。仮頂点のある成分のオイラー閉路を
追加辺で分割すると、下界と同じ本数のトレイルが得られます。追加辺が不要な成分は1本の閉路になります。
自己ループは無向の次数に2、有向の入次数と出次数に各1を数えます。
Hierholzer 法をスタックで実行するため、構築・出力を合わせて時間・領域 $O(N+M)$（頂点数 $N$、辺数 $M$）。

参考：[Hierholzer の原論文](https://zenodo.org/records/1447429)。
検証：[有向オイラー路](https://judge.yosupo.jp/problem/eulerian_trail_directed)、
[無向オイラー路](https://judge.yosupo.jp/problem/eulerian_trail_undirected)（1本で覆える場合のみ）。
一般の最小本数と全辺の被覆は独立した部分集合 DP で照合します。
