---
title: 任意交換・無向辺上の交換による列の並べ替え
documentation_of: ../../daily/algorithm/SwapRearrangement.hpp
---

## 問題

列 $P,Q$ が与えられる。指定された 2 頂点の値を交換する操作で $P$ を $Q$ に変形できるか判定し、可能なら交換列を 1 つ求める。

| 交換できる位置 | 到達するための必要十分条件 | 回数 |
|---|---|---|
| 任意の 2 位置 | 列全体で値ごとの個数が一致 | 実行可能な回数と下界。相異なる値の順列、または不一致位置の値が 3 種類以下なら最小 |
| 無向グラフの辺の両端 | 各連結成分で値ごとの個数が一致 | 実行可能な回数と下界。一般には最短でない |
| 直線上で隣り合う位置 | 列全体で値ごとの個数が一致 | 最小回数のみが必要なら既存の [隣接交換距離](../string/AdjacentSwapStringDistance.hpp.html) を使う |

## API

- `arbitrary_swap_plan(P,Q)` は `optional<ArbitrarySwapPlan>`。成功時の `swaps` は順番どおりに実行する 0 始まりの添字対。`swaps.size()` が回数で、`lower_bound` は任意の交換列に対する下界。
- `EdgeSwapPlan::build(P,Q,edges)` は `optional<EdgeSwapPlan>`。各添字対は無向辺。自己ループ・重複辺・孤立点を許す。`count()` は構成した交換の総数、`lower_bound()` は最小回数の下界。`for_each_swap(emit)` は各交換を実行順に `emit(i,j)` に渡す。必要なときだけ展開でき、同じ計画を繰り返し読み出せる。
- どちらも `minimum()` が真なら回数は最小。偽は「最小性未証明」であって、到達不能でも「必ず非最短」でもない。
- `P,Q` は同じ型の配列（`vector<int>`、`string` など）。値はコピー可能で、大小比較と等値比較が整合していること。長さが異なるか必要十分条件を満たさなければ `nullopt`、空列同士は 0 回。添字は `int`。長さが一致しているとき、範囲外の端点では `out_of_range` を送出する。

~~~cpp
#include "daily/algorithm/SwapRearrangement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1, 2, 3, 2}, q{2, 3, 1, 2};
    auto free = arbitrary_swap_plan(p,q);
    assert(free && free->minimum() && free->swaps.size() == 2);
    std::vector<std::pair<int,int>> edges{ {0,1},{1,2}};
    auto along = EdgeSwapPlan::build(p,q,edges);
    assert(along);
    along->for_each_swap([&](int i,int j){ std::swap(p[i],p[j]); });
    assert(p == q);
}
~~~

## 原理

任意交換では、一致位置を動かす必要はない。同じ値の出現を区別して元位置と目標位置を対応づけると、必要な任意交換の最小回数は「要素数 − 置換のサイクル数」。一致位置が長いサイクルの中にあれば、同じ値同士の割当を入れ替えてその位置を長さ 1 のサイクルにできる。

不一致位置 $i$ を値の有向辺 $P_i\to Q_i$ とみなす。値ごとの個数が一致することと、全頂点の入次数と出次数が一致することは同値。長さ $d$ のサイクルに沿って並ぶ位置は $d-1$ 回で直せる。まず逆向きの辺の対をすべて取り、残りを単純サイクルに分解する。

不一致位置が $m$ 個、取り出せる逆向き対が最大 $t$ 個なら、どの分解のサイクル数も $t+\lfloor(m-2t)/3\rfloor$ 以下（2 辺を組めなければ長さ 3 以上）。値が 3 種類以下なら残る単純サイクルはすべて長さ 3 で、この下界を達成する。値が相異なれば対応が一意なので、サイクル分解そのものが最小性を示す。

グラフ上では、成分内の任意の 2 頂点を結ぶ全域木上の道を利用する。距離 $d$ の道を端まで進み、最後の辺を除いて逆にたどると、中間の値をすべて復元しながら両端を交換できる（$2d-1$ 回）。長い操作列を展開せず、道の端点と LCA のみ保存する。

## 計算量

比較・コピーを定数時間、列長を $N$、辺数を $M$、実際に出力する交換回数を $K$ とする。任意交換は時間 $O(N\log N)$、空間 $O(N)$。辺交換の構築は時間 $O(N\log N + M\alpha(N))$、入力を除く空間 $O(N)$。構築後の回数の取得は $O(1)$、全列挙は $O(K)$ 時間・最大 $O(N)$ 作業領域。$K$ は二次になり得る。`count()` は `uint64_t`。
