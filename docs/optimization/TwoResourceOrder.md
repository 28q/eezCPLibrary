---
title: 2つの時間軸を同時に守る鎖と最小鎖被覆
documentation_of: ../../fast/optimization/TwoResourceOrder.hpp
---

## 問題

仕事 $i$ が2つの時間軸で区間 $[x_i^-,x_i^+]$、$[y_i^-,y_i^+]$ を占め、重みを持つ。前の仕事が次の仕事に先行するには、両方の時間軸で前の仕事の終了が次の開始より前でなければならない。

次の3つを求められる。

- 両軸で矛盾なく連結できる仕事の列のうち、重みの和が最大のもの。
- 互いに先行できない仕事のグループへの最小分割（最小反鎖分割）。
- すべての仕事をカバーする鎖の最小本数。仕事ごとに複製数を指定でき、複製を実体化する必要はない。

各軸で2本の平行線上の区間を台形の上下の辺とみなすと、既定の設定は台形が接触も交差もしない順序に対応する。例えば、2人がそれぞれの時刻表で同じ順に処理する仕事の最適な列を求められる。

## API

`eez::fast::TwoResourceOrder` を使う。仕事番号は0始まり。

| 項目 | 意味 |
| --- | --- |
| `Job{x_begin,x_end,y_begin,y_end,weight}` | 両軸の閉区間と仕事の重み。すべて符号付き64ビット。 |
| `Rules{x_touch,y_touch,x_gap,y_gap}` | 各軸の接触を許すかと、終了から次の開始までの必要間隔。間隔は符号なし64ビット。既定は両軸とも接触を許さず、間隔0。 |
| `analyze(jobs[,rules])` | 重み最大の鎖と反鎖分割情報を返す。 |
| `analysis.weight,chain` | 最適値（符号付き128ビット）と仕事番号の列。空の鎖も許す。 |
| `analysis.longest,level` | 個数での最長鎖長と、仕事ごとの0始まりのレベル。同じレベルがひとつの反鎖。 |
| `minimum_chain_cover(jobs[,copies[,rules]])` | 各仕事を `copies[i]` 回ずつカバーする最小鎖被覆。重みは無視する。省略時は各1回。 |
| `cover.number` | 必要な最小鎖数（符号なし128ビット）。 |
| `cover.starts[i],cover.ends[i]` | 仕事 $i$ から始まる鎖と、仕事 $i$ で終わる鎖の本数。 |
| `cover.links` | `Link{from,to,amount}` の列。 `from` の直後に `to` を置く箇所が `amount` 個あることを表す。 |

軸ごとに、前の終了に `gap` を足した値を次の開始と比較する。`touch` が偽なら $<$、真なら $\le$ を使う。区間の始点と終点が同じでもよいが、同じ仕事が自身に先行できる設定（両軸の接触を許し、両軸の実効長が0）は `std::invalid_argument`。逆向きの区間も不正。仕事数は `INT_MAX/2` 未満。

`cover.links` の辺の流量を各仕事に入る鎖と出る鎖に割り当てれば復元できる。先行関係は非巡回なので、任意に流量を対応付けても閉路はできない。各仕事1コピーなら、 `starts[i]==1` の仕事から後続をたどればよい。

## 計算量と仕組み

仕事数 $N\ge2$ で、両APIとも $O(N\log N)$ 時間、 $O(N)$ 領域。仕事が高々1件なら定数時間・領域。

- **重み最大の鎖・反鎖分割**：第1軸を走査し、すでに終了した仕事のDPを第2軸の終了座標に格納する。各開始イベントでは、第2軸で先行可能な範囲のDP最大値だけをセグメント木から取得する。個数での最長鎖長も同時に求めると、先行可能な2仕事のレベルは必ず異なり、レベルごとの反鎖分割が最小になる。
- **最小鎖被覆**：左側を終了した仕事のコピー、右側を開始した仕事のコピーとして最大二部マッチングを求める。走査中、開始した仕事には第2軸で先行可能な終了のうち最も遅いものから割り当ててよい。より早く終わった供給元を使う最適解があれば、遅い方と交換しても、早い方を後で必要な仕事に割り当てられる。1回ごとに供給か需要のどちらかを使い切るので、圧縮したリンクは $O(N)$ 本。

任意のDAGなら [DAGPathCover](https://28q.github.io/eezCPLibrary/daily/graph/DAGPathCover.hpp.html) が使える。こちらは、先行関係が2つの区間で与えられる場合に辺を列挙せず解く。

## 使用例

~~~cpp
#include "fast/optimization/TwoResourceOrder.hpp"
#include <cassert>
#include <vector>

int main() {
    using Order = eez::fast::TwoResourceOrder;
    const std::vector<Order::Job> jobs{ {0,2,0,2,8}, {3,4,3,4,7}, {1,3,0,3,11} };
    const auto best = Order::analyze(jobs);
    assert(best.weight == 15 && best.chain == std::vector<int>({0,1}));
    assert(best.longest == 2);
    const auto cover = Order::minimum_chain_cover(jobs, std::vector<Order::Count>{2,4,9});
    assert(cover.number == 13 && cover.links.size() == 1);
    assert(cover.links[0].from == 0 && cover.links[0].to == 1 && cover.links[0].amount == 2);
}
~~~

## 計測

重み最大鎖は二乗時間のDP（最適値と最長鎖長のみ）、最小鎖被覆はコピーと全辺を明示した上で既存の Hopcroft–Karp を実行する方式と比較した。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。最適値と返した鎖・圧縮リンクの実行可能性を検証した。

| 仕事数 | 展開後のコピー数 | 鎖解析：二乗DP | 鎖解析：本実装 | 被覆：展開＋マッチング | 被覆：本実装 |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 8,500 | 未計測 | 217.78 | 6.95 | 未計測 | 未計測 |
| 3,300 | 3,300 | 33.97 | 2.02 | 380.77 | 1.29 |
| 1,150 | 2,845 | 2.58 | 0.65 | 161.46 | 0.53 |
| 50 | 50 | 0.0045 | 0.0111 | 0.0260 | 0.0071 |

小さい仕事列の鎖解析では、単純な二乗DPの方が速いことがある。計測用コードは `benchmarks/two_resource_order.cpp`。

## 参考

- [Felsner・Müller・Wernisch, Trapezoid graphs and generalizations, geometry and algorithms](https://doi.org/10.1016/S0166-218X(96)00013-3)
