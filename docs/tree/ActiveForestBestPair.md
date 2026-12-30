---
title: 動的な有効頂点対のパス重み＋両端費用の最小値・最大値（森）
documentation_of: ../../fast/tree/ActiveForestBestPair.hpp
---

## 問題

符号付き重みを持つ森と頂点ごとの費用が与えられる。頂点をオンラインで有効・無効にするたびに、同じ連結成分の相異なる有効頂点 $u,v$ について

$$
\operatorname{path\_sum}(u,v)+\operatorname{fee}(u)+\operatorname{fee}(v)
$$

を最小（または最大）にする組を求める。頂点を2グループに分け、異なるグループの頂点だけを組にすることもできる。

同じ値なら、頂点番号を昇順に並べた組が辞書順で最小のものを返す。負の辺重みでは通常の距離の公理を仮定せず、木の唯一のパスの重みの和を使う。

## API

`eez::fast::ActiveForestBestPair` を使う。頂点番号は0始まり。

| 項目 | 意味 |
| --- | --- |
| `ActiveForestBestPair(n,edges[,fees[,side[,objective]]])` | 森を前処理する。 `Edge{u,v,weight}` の重みは符号付き64ビット。最初は全頂点が無効。 |
| `fees` | 頂点ごとの符号付き64ビットの費用。省略時はすべて0。 |
| `side` | 0または1を格納する `std::uint8_t` の列。指定時は異なる番号のグループ間だけを対象にする。省略時は制約なし。 |
| `Objective::minimum / maximum` | 最小化または最大化。既定は最小化。 |
| `set_active(v[,enabled])` | 既定は有効化。実際に状態が変わったときだけ `true`。 |
| `active(v)` | 現在の有効状態。 |
| `best()` | `Pair{value,first,second}`。値は符号付き128ビット、頂点番号は昇順。対象の組がなければ `std::nullopt`。 |

森・費用・グループは前処理後に変えられない。単一の始点から最も近い有効頂点を探す場合は [SignedActiveTreeExtrema](https://28q.github.io/eezCPLibrary/daily/tree/SignedActiveTreeExtrema.hpp.html)、非負辺の木で費用なしの最大距離だけが必要なら [ActiveTreeDiameter](https://28q.github.io/eezCPLibrary/daily/tree/ActiveTreeDiameter.hpp.html) も参照。

## 計算量と仕組み

頂点数 $N\ge2$ で、前処理 $O(N\log^2 N)$、領域 $O(N\log N)$、有効・無効の変更 $O(\log^2 N)$、最良ペアの取得 $O(1)$。頂点が高々1つなら、構築・更新・取得はいずれも定数。

重心分解で、2頂点が初めて異なる枝に分かれる重心を考える。その2頂点を結ぶパスは必ずその重心を通る。重心自身は単独の枝として扱う。したがって、各枝・各グループで、重心からのパス和と頂点費用の和が最良の頂点だけを候補として持てばよい。

各枝の頂点をグループと順位で並べ、有効状態を Fenwick 木に入れる。重心では異なる枝の候補だけを組にする。グループ制約ありで、各グループの最良候補が同じ枝にある場合は、片方だけを次点の枝に替える2通りを比べる。頂点 $v$ の切り替え時は $v$ が属する重心の候補だけを更新する。$N\ge2$ なら該当する重心は $O(\log N)$ 個。

## 使用例

~~~cpp
#include "fast/tree/ActiveForestBestPair.hpp"
#include <cassert>
#include <vector>

int main() {
    using Index = eez::fast::ActiveForestBestPair;
    const std::vector<Index::Edge> edges{ {0,1,7}, {1,2,-10}, {1,3,2} };
    const std::vector<Index::I> fees{2,0,1,-1};
    const std::vector<std::uint8_t> side{0,0,1,1};
    Index index(4, edges, fees, side);
    index.set_active(0);
    index.set_active(2);
    index.set_active(3);
    assert(index.best() == (Index::Pair{0,0,2}));
    index.set_active(2, false);
    assert(index.best() == (Index::Pair{10,0,3}));
}
~~~

## 計測

状態が変わるたびに、符号付きの木DPを全頂点で線形時間でやり直す方式と比較した。比較側も状態が変わらないとき、また必要なグループが空のときは計算を省く。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。全変更で値と頂点番号が一致した。

| 入力 | 頂点数 | 変更数 | 線形DP | 本実装 |
| --- | ---: | ---: | ---: | ---: |
| 符号付きの木・2グループ・最小化 | 18,000 | 5,100 | 792.70 | 37.03 |
| 符号付きの鎖・最大化 | 20,000 | 4,300 | 1,151.83 | 59.66 |
| 符号付きの星形・2グループ | 26,000 | 5,000 | 734.99 | 11.04 |
| 小さな木 | 80 | 22 | 0.0188 | 0.0437 |
| 変更が少数 | 18,000 | 4 | 2.82 | 22.61 |

変更が少ない場合は前処理が支配的なので、線形DPのやり直しが速いことがある。計測用コードは `benchmarks/active_forest_best_pair.cpp`。

## 参考

- [Gawrychowski・Landau・Mozes・Weimann, The Nearest Colored Node in a Tree](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.CPM.2016.25) — 色付き木の動的問い合わせにおける重心分解。ここでは固定された森全体の最良ペア・費用・符号付きパス和に使う。
