---
title: 動的関数グラフの k ステップ先・経路モノイド積
documentation_of: ../../fast/graph/DynamicFunctionalGraphFold.hpp
---

## 問題

各頂点から出る辺の行き先と値が一つずつ与えられる。
辺の行き先や値を更新しながら、指定頂点から $k$ 辺進んだ先と、通った辺の値を通過順に結合した結果を求める。

例えば、各頂点からの移動時に関数を一つ適用する場合、途中で行き先や関数が変わっても、
$k$ 回移動した先と適用順を保った合成を求められる。

## API

名前空間は `eez::fast`。頂点番号は $0$ 始まり。

- `DynamicFunctionalGraphFold(next, labels, identity, combine)`：行き先列と辺値列をコピーする。
  長さが異なる場合は `invalid_argument`。空・自己ループを許す。結合は結合律と単位元を持てばよく、
  可換である必要はない。`combine(a,b)` は区間 a の後に区間 b を続ける順序。
- `set_next(v,u)`：頂点 v の行き先だけを u に更新する。v の辺値は変えない。
- `set_label(v,x)`：頂点 v の出辺の値だけを x に更新する。閉路を木として表すために補助的に外した辺にも、その出発頂点の値がある。
- `fold_and_jump(v,k)`：`{endpoint,aggregate}` を返す。歩数 k は `uint64_t`。
  0 歩では `{v,identity}`、1 歩の集約は **出発頂点** v の辺値。
- `fold(v,k)` は集約だけ、`jump(v,k)` は到着頂点だけを返す。
- `orbit(v)`：最初に入る閉路頂点 `entry`、そこまでの `tail_length` と `cycle_length` を返す。
  `size()`、`next(v)`、`label(v)` で現在の構成を取得できる。

範囲外の頂点番号は `out_of_range`、`INT_MAX` を超える頂点数は `length_error`。
値はコピー・ムーブ・代入が可能で、それらの操作と結合は例外を送出しないものとする。
結合は入力値を書き換えず、必要な算術範囲を満たすものとする。
`jump`・`orbit`・集約照会は補助木を変更し、その際に結合を呼ぶことがあるため、`const` では呼べない。

~~~cpp
#include "fast/graph/DynamicFunctionalGraphFold.hpp"
#include <cassert>
#include <cstdint>
#include <functional>
#include <span>

int main() {
    const int next[]{1, 2, 1};
    const std::uint64_t costs[]{4, 7, 1};
    eez::fast::DynamicFunctionalGraphFold graph(
        std::span<const int>(next), std::span<const std::uint64_t>(costs),
        std::uint64_t(0), std::plus<>());
    const auto first = graph.fold_and_jump(0, 3);
    assert(first.endpoint == 1 && first.aggregate == 12);
    graph.set_next(2, 0);
    graph.set_label(1, 10);
    const auto second = graph.fold_and_jump(0, 4);
    assert(second.endpoint == 1 && second.aggregate == 19);
}
~~~

## 計算量

値のコピー・代入と結合を定数時間とする。頂点数 $N\ge2$ で構築 $O(N\log N)$、領域 $O(N)$。行き先と辺値の更新、ジャンプ、閉路情報は償却 $O(\log N)$。
$k\ge2$ 歩の集約は、補助木の操作と周回部分の累乗に償却 $O(\log N+\log k)$。1歩は償却 $O(\log N)$、0歩は補助木を操作せず定数時間。頂点が1つなら補助木の費用は定数で、$k\ge2$ 歩の集約は $O(\log k)$。空グラフの構築は定数時間。

各閉路から1辺だけを外して、残りを根つき link-cut tree で持つ。補助木の経路順と反対向きの積を保持する。
木を上る部分は到着頂点の辺値を除いて集約する。閉路では外した出辺から1周分を取り、二乗法で必要な周回数を結合する。

行き先・辺値に更新がなければ [FunctionalGraphFold](https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraphFold.hpp.html) を、
集約が不要なら [DynamicFunctionalGraph](https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html) を使える。
少数歩だけ進む場合は、直接移動する方法のほうが速いこともある。

## 実測

`benchmarks/dynamic_functional_graph_fold.cpp`。GCC 14、`-O3 -mno-avx -mno-avx2`、固定シード。
5 状態の非可換な写像を結合し、集約と到着先を比較した。時間は前処理・更新も含む交互実行の中央値。
静的再構築は更新後に初めて照会されたときだけ再構築する。

| 頂点数・照会数・条件 | 直接たどる | 動的集約 | 静的版（必要時は再構築） |
| --- | ---: | ---: | ---: |
| 24,000・3,300・長い経路、更新あり | 477.8 ms | 12.1 ms | 736.6 ms |
| 24,000・15,000・0〜3歩、更新あり | 1.05 ms | 18.3 ms | 3,390 ms |
| 80,000・42,000・更新なし | 211.6 ms | 98.5 ms | 32.2 ms |

重みなしの既存版も、変更前の実装と同じ出力を比較した。この環境でのオブジェクトの大きさは両者とも72バイト。
同一 CPU に固定した最後の比較（55,000 頂点・75,000 操作）では、長い経路が 38.31 → 39.13 ms、
乱数グラフが 56.40 → 56.11 ms。反復間で数％のばらつきがあり、既存版自体の高速化は主張しない。

検索例：動的関数グラフ、辺ラベル、関数合成、閉路の周回、dynamic functional graph monoid fold。
