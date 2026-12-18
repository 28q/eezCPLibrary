---
title: 双極向き付け・st 番号付け
documentation_of: ../../daily/graph/BipolarOrientation.hpp
---

無向グラフと相異なる頂点 $s,t$ に対し、全頂点が $s$ から $t$ への有向路上にある非巡回な向き付けを求める。
$s,t$ が隣接している必要はなく、仮の $s$–$t$ 辺は出力に含めない。

## API

`eez::daily::bipolar_orientation(n, edges, s, t)` に 0-index の端点対 `std::span<const std::pair<int,int>>`
と相異なる s, t を渡します。並行辺を扱えますが、自己ループは受け付けません。
範囲外の頂点は `std::out_of_range`、負の頂点数・自己ループ・s=t は `std::invalid_argument` です。

- 成功時は `failure` が空です。`rank[v]` は v の番号、`order[i]` は番号 i の頂点です。
  番号の小さい端点から大きい端点へ辺を向ける。辺ごとの向きを並べた配列は返さない。s の番号は0、t は n−1 です。
- `lower_edge[v]` / `higher_edge[v]` は、番号の小さい／大きい隣の頂点へ通じる入力辺番号です。
  それぞれ s / t だけが空。各辺はその方向の候補のうち入力 ID が最小のもの。任意の頂点から `lower_edge` を逆向きにたどって得た接頭部分を反転し、`higher_edge` を順方向にたどった接尾部分をつなぐと、その頂点を通る $s\to t$ 路を復元できる。
- 失敗時は `failure` だけが入り、ほかの配列は空。 `Kind::unreachable` では `first=s` から
  `second` へ元のグラフで到達できず、`cut=-1` です。
  `Kind::articulation` では、元のグラフに仮の s–t 辺を加えて頂点 `cut` を削除すると、
  `first` と `second` が異なる連結成分に分かれます。

```cpp
#include "daily/graph/BipolarOrientation.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 2}, {2, 3} };
    const auto a = bipolar_orientation(4, edges, 0, 3);
    assert(!a.failure && a.rank[1] == 1 && a.lower_edge[1] == 0);
    const auto b = bipolar_orientation(4, edges, 1, 3);
    assert(b.failure && b.failure->kind == BipolarFailure::Kind::articulation);
}
```

## アルゴリズムと計算量

頂点数 $N$、辺数 $M$ として時間・領域 $O(N+M)$。辺のない入力では有効な $s,t$ を検査した後に定数時間で非連結の証明を返す。得られた辺番号をたどって長さ $L$ の経路を復元するのに $O(L)$。
仮の s–t 辺を最初に使う深さ優先探索で lowlink を求め、連結でない場合や関節点がある場合は証明を返します。
それ以外は、lowlink が指す頂点に記録された符号に応じて各頂点を親の直前または直後に挿入します。
入力辺だけを使う向き付けであり、仮の s–t 辺は結果に含めません。
探索には再帰を使いません。

参考：[Tarjan, Two Streamlined Depth-First Search Algorithms](https://www.cs.princeton.edu/courses/archive/fall03/cs528/handouts/two_stremlined.pdf)。
検証：[st-Numbering](https://judge.yosupo.jp/problem/st_numbering)。
