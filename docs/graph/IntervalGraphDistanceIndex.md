---
title: 区間グラフの最短距離と経路復元
documentation_of: ../../fast/graph/IntervalGraphDistanceIndex.hpp
---

## 問題

$N$ 個の区間が与えられる。重なる 2 区間の間を 1 回で移動できるとき、指定した 2 区間間の**最少移動回数**を求める。区間の包含・重複を許し、辺を列挙しない。同じ入力に対して何度も問い合わせる場合に使う。

## API

- `eez::fast::IntervalGraphDistanceIndex g(intervals[, mode])`：`eez::daily::ColorInterval{left,right}` の列から構築する。端点は符号付き 64 bit。
- `IntervalOverlap::HalfOpen`（既定）は $[l,r)$。端だけ接する 2 区間はつながらず、空区間は孤立する。`IntervalOverlap::Closed` は $[l,r]$。端で接すれば移動でき、$[l,l]$ は 1 点を持つ。
- `distance(i,j)`：0 始まりの入力番号を渡す。同じ頂点なら 0、到達不能なら −1。
- `shortest_path(i,j)`：最短経路を入力番号の列で返す。両端を含み、到達不能なら空。同長の経路はどれでもよい。
- $l>r$ は `invalid_argument`、無効な番号は `out_of_range`。頂点数は `INT_MAX` 以下。

~~~cpp
#include "fast/graph/IntervalGraphDistanceIndex.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const ColorInterval s[]{ {0,2}, {2,4}, {4,6}, {5,5}, {9,10} };
    const eez::fast::IntervalGraphDistanceIndex closed(s,IntervalOverlap::Closed);
    assert(closed.distance(0,3)==3);             // [0,2]→[2,4]→[4,6]→[5,5]
    assert(closed.shortest_path(3,0)==std::vector<int>({3,2,1,0}));
    assert(closed.distance(0,4)==-1);
    const eez::fast::IntervalGraphDistanceIndex half_open(s);
    assert(half_open.distance(0,1)==-1);         // 端点 2 で接するだけ
}
~~~

## 計算量

| 操作 | 時間 | 追加空間 |
|---|---|---|
| 構築 | $O(N\log N)$ | $O(N)$ |
| 距離 | $O(1)$ | $O(1)$ |
| 経路復元 | 経路上の頂点数に比例（到達不能なら $O(1)$） | 出力のみ |

## 仕組み

**極大区間に絞る。** 空でない区間を左端の昇順、同じ左端なら右端の降順で並べる。右端の最大値を更新したものだけを残すと、互いに包含しない区間が残り、左右の端点がどちらも狭義単調増加する。最短経路の内部の区間を、それを含む極大区間で置き換えても、前後との交わりは消えない。

交わらない区間 $x,y$ を左から右に結ぶとする。最初の一手には $x$ と交わる最も右の極大区間 $a$、最後の一手の直前には $y$ と交わる最も左の極大区間 $b$ を使えばよい。より右から出発するほど同じ移動回数で進める右端は左には戻らず、より左の到着目標に届くのに必要な手数は増えないからである。$a\ge b$ なら共通の極大区間を 1 つ挟んで距離 2。$a<b$ なら極大区間間の距離に 2 を加える（別成分なら到達不能）。

**極大区間間の距離を定数時間にする。** 各極大区間 $i$ と交わる最も右の極大区間を $p(i)$ とする。これは単調非減少で、連結成分の右端以外では $p(i)>i$。$p(i)$ を親にした木では、右への 1 手で到達できる最遠位置が親になる。したがって $a<b$ の距離は、親を何回たどると初めて位置 $b$ 以上になるかに等しい。

親の位置が単調なので、右の頂点ほど深さは大きくならない。木の子を区間順に DFS し、深さ $d_i$ と先行順番号 $t_i$ を記録する。同じ木で $a<b$ のとき、同じ深さにある頂点の位置順は先行順と一致する（親の位置が単調で、兄弟も位置順）。$a$ を $b$ と同じ深さまで持ち上げた先が $b$ より左なら、もう 1 手が要る。これは $t_a<t_b$ と等しいので距離は $d_a-d_b+[t_a<t_b]$ になる。経路が必要なら、次の最遠位置が $b$ 以上になるまで親をたどり、最後に $b$ を選ぶ。

関連研究：[Gavoille–Paul, Optimal Distance Labeling for Interval Graphs and Related Graph Families](https://doi.org/10.1137/050635006)。本実装は端点列を受け取る索引で、任意のグラフが区間グラフかの認識や、論文の最適ビット数のラベルは提供しない。

## 実測例

同じ極大区間へのジャンプを二分累乗法で求める比較実装と照合した。GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回交互の中央値。入力生成を除き、構築と距離問い合わせの合計時間。

| 入力（12 万区間、60 万組） | 二分累乗法 | 本実装 |
|---|---:|---:|
| 一様な連鎖（全区間が極大） | 509 ms | 67.5 ms |
| 長さが不均一な連鎖 | 327 ms | 47.7 ms |
| 包含を含む連鎖 | 235 ms | 47.3 ms |
| 成分が分かれた疎な区間群 | 54.2 ms | 44.0 ms |
| 閉区間が端で接する密な群 | 111 ms | 35.4 ms |

64 区間・問い合わせ 4 組では本実装の方が遅かった（約 4 µs 対 11 µs）。[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/interval_graph_distance_index.cpp)。
