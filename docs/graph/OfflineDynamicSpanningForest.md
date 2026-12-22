---
title: 辺の追加・削除・重み変更をまとめて処理する最小全域森
documentation_of: ../../fast/graph/OfflineDynamicSpanningForest.hpp
---

## 問題

無向グラフの辺と、各辺の有効・無効および重みの変更列が与えられる。変更前と各変更後について、有効辺からなるグラフの最小全域森の重みと連結成分数を求める。必要なら、初期の森に含まれる辺と、その後に出入りした辺も求める。

辺の端点は固定し、変更はすべて先に与える。追加する辺は、最初は無効な辺として登録する。多重辺は入力番号で区別し、自己ループは森には入らない。負の重みも使える。

## API

`eez::fast::OfflineDynamicSpanningForest` を使う。頂点・辺の番号は0始まり。

| 項目 | 意味 |
| --- | --- |
| `Edge{u,v,weight}` | 登録辺。初期重みは符号付き64ビットか、無効を表す `std::nullopt`。 |
| `Update{edge,weight}` | 指定辺の重みを置き換える。無効な辺に重みを与えると追加、`std::nullopt` を与えると削除。 |
| `solve(vertices,edges,updates[,include_trace])` | 初期状態とすべての変更後の答えを返す。差分復元は既定で無効。 |
| `result.states[t]` | 最初の $t$ 件の変更を適用した状態。 `weight` は符号付き128ビットの重みの和、`components` は孤立頂点も含む連結成分数。 |
| `result.trace->initial_edges` | 差分復元を有効にしたときの、初期の森に含まれる辺番号。昇順。 |
| `result.trace->changes[i]` | 変更 $i$ で森に `added`、森から `removed` された辺番号。追加・削除それぞれ高々1本。該当しなければ `std::nullopt`。 |

森は常に $(\text{重み},\text{辺番号})$ の昇順で Kruskal 法を実行したものと一致する。森の辺集合が同じでも、採用済みの辺の重みを更新すると答えの重みは変わる。元と同じ重みを設定する変更や、自己ループの変更は森に影響しない。

## 計算量と仕組み

頂点数を $N$、登録辺数を $M$、変更数を $Q$、同じ重みが続く有効区間の総数を $V$ とする。$V$ は初期有効辺数と、実際に重みか有効性が変わる変更数の和以下。変換と出力の走査は $O(N+M+Q+V)$。最小全域森の計算は既存の [IntervalMSF](https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html) と同じ。変更数と生成される有効区間数には `INT_MAX` を基準とした上限がある（$$Q<\mathrm{INT\_MAX}$$、$$V\le\mathrm{INT\_MAX}$$）。

このAPIは、変更列から辺ごとに固定重みの有効区間を作る薄い変換層。元の辺番号順に区間を登録することで、区間に付く番号で同点を比較しても元の辺番号順と一致する。同じ元の辺に属する有効区間同士は重複しない。

内部では IntervalMSF が不変辺の削減と縮約を行う。復元時は、同じ元の辺の採用区間が連続していればつなぐ。したがって、採用済みの辺の重みだけが変わって、森の構成が同じ時刻には差分を出さない。各状態には孤立頂点も含める。

## 使用例

~~~cpp
#include "fast/graph/OfflineDynamicSpanningForest.hpp"
#include <cassert>
#include <optional>
#include <vector>

int main() {
    using Forest = eez::fast::OfflineDynamicSpanningForest;
    const std::vector<Forest::Edge> edges{
        {0,1,1}, {1,2,3}, {0,2,std::nullopt},
    };
    const std::vector<Forest::Update> updates{ {2,2}, {0,std::nullopt}, {1,-4} };
    const auto r = Forest::solve(3, edges, updates, true);
    assert(r.states[0].weight == 4 && r.states[1].weight == 3);
    assert(r.trace->changes[0].added == 2 && r.trace->changes[0].removed == 1);
    assert(r.states[2].weight == 5 && r.states[3].weight == -2);
    assert(!r.trace->changes[2].added && !r.trace->changes[2].removed);
}
~~~

## 計測

順序付き集合で更新後の辺順を維持し、各時刻で Kruskal 法を再実行する方式、および手動で有効区間に変換して IntervalMSF を呼ぶ方式と比較した。前処理・差分復元込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。重み・連結成分数・辺の出入りは全時刻で一致した。

| 入力 | $N$ | $M$ | $Q$ | 順序維持＋再計算 | このAPI | 手動の有効区間変換 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 広く重みを変更・削除 | 4,200 | 18,500 | 4,000 | 2,763.73 | 16.78 | 20.79 |
| 16本だけ繰り返し変更 | 3,600 | 16,000 | 5,200 | 3,646.39 | 12.64 | 11.89 |
| 鎖と1本の辺の追加・削除 | 2,800 | 2,800 | 3,000 | 126.18 | 1.36 | 1.40 |
| 小さなグラフ、変更3回 | 95 | 220 | 3 | 0.0355 | 0.0249 | 0.0287 |
| すべて同じ重みへの再設定 | 1,800 | 7,200 | 3,000 | 1.99 | 1.53 | 1.75 |

手動の有効区間変換と同程度の速度で、元の辺番号による差分を直接受け取れる。計測用コードは `benchmarks/offline_dynamic_spanning_forest.cpp`。

## 参考

- [Eppstein, Offline Algorithms for Dynamic Minimum Spanning Tree Problems](https://ics.uci.edu/~eppstein/pubs/Epp-TR-92-04.pdf)

縮約と削減は既存の IntervalMSF の実装を使う。
