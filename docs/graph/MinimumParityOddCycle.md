---
title: 辺ラベルの XOR が 1 となる最短閉路 (MinimumParityOddCycle)
documentation_of: ../../daily/graph/MinimumParityOddCycle.hpp
---

非負重みと 0/1 ラベルが辺に付いた無向グラフが与えられる。辺ラベルの XOR が 1 となる単純閉路のうち、重みの総和が最小のものを求める。

## 問題例

辺ごとに「状態を反転するか」が指定されている。出発状態を反転させて戻る最短の閉路を求める。全てのラベルを 1 にすると最短奇閉路になる。

## API

- `minimum_parity_odd_cycle(n,edges)`: 辺は `ParityCycleEdge{u,v,weight,bit=true}`。頂点数は $0$ 以上 `INT_MAX / 2` 以下。自己ループと多重辺を許す。ビット1の自己ループは1辺の閉路、ラベルの異なる平行辺2本は2辺の閉路になる。全ラベルが 1 の場合は通常の奇閉路。
- 可能なら最小 `weight`、巡回順の `edge_ids` と `vertices` を返す。頂点列は始点を末尾にも置く。重みが同じなら辺数を最小化。
- XOR が 1 の閉路がないか、全ての該当閉路の重みが `uint64_t` に収まらない場合は `nullopt`。上限ちょうどの重みは有効。同じ重み・辺数の解の間で選び方は未規定。

## 計算量

時間 $O(N+M+\sum_C N_C(N_C+M_C)\log(M_C+2))$、領域 $O(N+M)$。
$N,M$ は頂点・辺数。和は XOR が 1 となる閉路を含む連結成分 $C$ のみで取り、$N_C,M_C$ はその成分の頂点・辺数。 C++20、AVX2 不要です。

矛盾しない連結成分を色付けで除外する。残りの成分では XOR の累積値で頂点を二層に分け、同じ頂点の異なる層を結ぶ最短歩道を比較する。重みの後に辺数を最小化すると、全体の最適解は単純閉路になる。

```cpp
#include "daily/graph/MinimumParityOddCycle.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<ParityCycleEdge> edges{ {0,1,3,true}, {0,1,4,false}, {1,2,1,true} };
        const auto a = minimum_parity_odd_cycle(3,edges);
        assert(a && a->weight == 7 && a->edge_ids.size() == 2);
}
```
