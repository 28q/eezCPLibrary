---
title: 重み付き軸平行線分への最近距離
documentation_of: ../../fast/geometry/OrthogonalSegmentNearest.hpp
---

## 問題

符号付き重み $w_i$ が付いた水平・垂直線分 $S_i$ と、問い合わせ点 $p_j$ が与えられる。各点について

$$
\min_i \left(w_i+\min_{x\in S_i}d(p_j,x)\right)
$$

と、それを達成する線分・線分上の点を求める。距離 $d$ はマンハッタン距離（$L_1$）またはチェビシェフ距離（$L_\infty$）を選べる。例えば、候補の線分ごとに利用費が異なるとき、移動距離と利用費の合計を多くの出発点について求められる。

線分は両端点を含み、重なり・交差・長さ0を許す。入力時の端点順は問わない。

## API

`eez::fast::OrthogonalSegmentNearest` の型と関数を使う。

| 項目 | 意味 |
| --- | --- |
| `Segment{a,b,weight}` | 2個の `Point{x,y}` と重み。座標・重みは符号付き64ビット。重みの既定値は0。 |
| `solve(segments,queries,metric[,options])` | 入力順にまとめて回答する。距離の既定値は `Metric::manhattan`。 |
| `Metric::chebyshev` | チェビシェフ距離を選ぶ。 |
| `result.at[j]` | 問い合わせ $j$ の `optional<Answer>`。線分がない場合は `std::nullopt`。 |
| `answer.score, segment, point` | 費用の最小値（符号付き128ビット）、線分の0始まりの番号、線分上で最小値を達成する点。 |
| `Options{backend,direct_budget,tree_budget}` | 計算方式（既定 `automatic`）、自動選択で全探索を使う比較回数上限（既定50万）、木の明示的な探索予算（既定0）。 |
| `result.tree_queries, sweep_queries` | 空間木・走査で確定した問い合わせ数。全探索では両方0。 |

同じ最小値を達成する線分が複数あれば、元の配列で最初の線分を選ぶ。返す点は問い合わせ座標をその線分上に収めた点であり、最小値を達成する点が複数あっても一意に決まる。斜めの線分は `std::invalid_argument`。

## 計算量

線分が $N$ 本、問い合わせが $Q$ 個で、$K=N+Q$。

| `Backend` | 時間 | 主な使い所 |
| --- | --- | --- |
| `sweep` | $O(K\log K)$ | 広い問い合わせや線分が重なり合うときも上界がほしい |
| `direct` | $O(NQ+K)$ | 問い合わせ・線分が少ない |
| `box_tree` | $N\ge2$ で $O(N\log N+NQ+K)$ | 短い線分に対して、局所的な問い合わせが多い |
| `automatic` | 既定では $O(K\log K)$ | 入力の分布が分からない |

どの方式も、出力込みの領域は $O(K)$。$K\le1$ では定数時間・領域。`box_tree` で $N\le1$ の場合、前処理は定数時間で、全回答に $O(Q)$ 時間。

`automatic` はまず線分数と問い合わせ数の積から全探索を候補にする。積が上限を超えると空間木を試し、先頭の最大32問の探索量を目安に予算を調整する。上限に達しても確定済みの答えは再計算せず、未確定分だけを走査に渡す。予算には木のノード訪問と葉にある線分の比較を含む。予算0は既定の自動調整を表し、全探索・木の予算を手動で大きくすると、既定の計算量上界を越えうる。探索予算は正しさに影響しない。

## 仕組み

線分上の最近点として、端点または垂線の足を選べる。

- **端点**：問い合わせを基準に平面を4象限に分ける。各象限では重み付きマンハッタン距離の最小化を線形式の最大値に変換し、座標順の走査と Fenwick 木で求める。チェビシェフ距離の場合は $(x+y,x-y)$ に変換し、距離と重みをともに2倍して比較する。
- **垂線の足**：例えば水平線分では、問い合わせの $x$ 座標が線分の区間に入るものから、高さの差と重みの和が最小のものを探す。高さ順の正逆2回の走査で、区間の最大値更新・1点の問い合わせにできる。垂直線分も同様。

空間木は、節点の包囲長方形までの距離に、配下の最小重みを足したものを費用の下界に使う。負の重みでも枝刈りは厳密。

## 使用例

~~~cpp
#include "fast/geometry/OrthogonalSegmentNearest.hpp"
#include <cassert>
#include <vector>

int main() {
    using Nearest = eez::fast::OrthogonalSegmentNearest;
    const std::vector<Nearest::Segment> segments{
        { {0,0}, {5,0}, 3 },
        { {2,3}, {2,7}, -2 },
    };
    const std::vector<Nearest::Point> queries{ {4,4}, {0,1} };
    const auto r = Nearest::solve(segments, queries);
    assert(r.at[0] && r.at[0]->score == 0 && r.at[0]->segment == 1);
    assert(r.at[0]->point.x == 2 && r.at[0]->point.y == 4);
    assert(r.at[1] && r.at[1]->score == 2);
}
~~~

## 計測

チェビシェフ距離について、同じ問い合わせを4方式で処理し、全方式の答えが一致することを確認した。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。

| 入力 | $N$ | $Q$ | 全探索 | 空間木 | 走査 | 自動 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 長い水平・垂直線分の混在 | 8,500 | 9,000 | 544.42 | 55.86 | 61.86 | 56.57 |
| 短い線分 | 16,000 | 8,000 | 841.13 | 16.23 | 96.87 | 15.38 |
| 正負の重みが付いた長い線分 | 18,000 | 8,000 | 867.74 | 79.74 | 107.08 | 85.26 |
| 問い合わせが少数 | 20,000 | 12 | 1.35 | 10.28 | 71.90 | 1.32 |
| 問い合わせの垂線と交わる長い平行線分 | 9,000 | 6,200 | 315.46 | 719.45 | 29.63 | 33.81 |

短い線分では空間木のほうが速く、少数の問い合わせでは全探索が速い。最下行は空間木が苦手な構成で、自動は32問の後に走査へ切り替えた。計測用コードは `benchmarks/orthogonal_segment_nearest.cpp`。

## 参考

- [Graf・Hinrichs, A plane sweep algorithm for the all nearest neighbors problem for a set of convex planar objects](https://www.eurocg.org/tizian.cs.uni-bonn.de/EuroCG93/gh-psaan-93.pdf)
- [Song ほか, P2Seg: Distance query from point to segments](https://www.sciencedirect.com/science/article/pii/S0010448525001083)

どちらも関連研究。この実装の計算量は上記の軸平行線分・2距離への特殊化に対するもの。
