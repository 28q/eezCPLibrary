---
title: 根付き森の重み付き L1 単調回帰
documentation_of: ../../fast/optimization/ForestIsotonicRegression.hpp
---

## 問題

根付き森の頂点 $v$ に、整数ラベル $x_v$ を割り当てる。頂点ごとの範囲と、親から子への最小増分

$$
L_v\le x_v\le U_v,\qquad
x_v\ge x_{\mathrm{parent}(v)}+g_v
$$

を満たす中で、観測値からの誤差の合計を最小にする。頂点 $v$ の観測値 $a$ ごとに、下回った側の重み $w_-$、上回った側の重み $w_+$ を指定し、

$$
w_-\max(0,a-x_v)+w_+\max(0,x_v-a)
$$

を費用とする。

増分0と対称な重みで、通常の重み付き $L_1$ 単調回帰になる。例えば、木の階層に沿うほど値を小さくできないときの推定や、親子の必要間隔を守ったラベルの調整に使える。

## API

`eez::fast::ForestIsotonicRegression` を使う。

| 項目 | 意味 |
| --- | --- |
| `Vertex{parent,gap,lower,upper}` | 親の頂点番号、子ラベルの最小増分、下限、上限。根の親は `-1`、根の増分は無視する。 |
| `Observation{vertex,target,below,above}` | 頂点番号、観測値、下回る費用の重み、上回る費用の重み。重みの既定は両方1。 |
| `solve(vertices,observations)` | 実行可能なら `Result`、そうでなければ `std::nullopt`。 |
| `result.labels` | 費用が最小のラベル列。複数ある場合は、各頂点で同時に最小となるラベル列を返す。 |
| `result.cost` | 最小費用。符号なし128ビットを超えた場合は `std::nullopt`。その場合もラベルは返す。 |

ラベル・観測値・増分は符号付き64ビット。重みは符号なし64ビットで、0も使える。頂点に複数の観測値を付けても、付けなくてもよい。頂点番号は親が先でも後でもよく、複数の根を許す。不正な番号・閉路・下限が上限を超えた入力は `std::invalid_argument`。頂点数は `INT_MAX` 以下、観測数は `UINT32_MAX` 未満（さらに `PTRDIFF_MAX` 未満）。

## 計算量と仕組み

頂点数 $N$、観測数 $K$ に対し、$N+K\ge2$ なら時間 $O((N+K)\log(N+K))$、領域 $O(N+K)$。$N+K\le1$ なら定数時間・領域。

1. 根からの必要増分の和を各ラベルから引き、親 $\le$ 子に変換する。各頂点の上限を、その部分木に含まれる変換後の上限の最小値で抑える。
2. 頂点の値を固定したときの部分木の最小費用を、凸な区分線形関数とみなす。子が親より小さくない条件を課した費用の傾きは非負。傾きが増える点を併合できる最小ヒープで管理する。
3. 観測値が作る傾きの増分を足し、下回る側の重みの合計分だけ左から取り除く。傾きが初めて非負になる位置が、制約を課す前の最小点。下限より左の残りの増分は下限に移し、上限に達するまで最小点がない場合は上限を選ぶ。
4. 根から順に、局所の最小点と親のラベルの大きい方を選んで復元する。増分を戻す前の座標で比較する。

各観測の増分は一度追加する。下限で増分をまとめる際は各頂点で高々1要素を戻すだけなので、ヒープの操作回数は $O(N+K)$。

## 使用例

~~~cpp
#include "fast/optimization/ForestIsotonicRegression.hpp"
#include <cassert>
#include <vector>

int main() {
    using Fit = eez::fast::ForestIsotonicRegression;
    const std::vector<Fit::Vertex> tree{
        { -1, 0, 0, 10 },
        { 0, 2, 0, 10 },
        { 0, 0, 0, 10 },
    };
    const std::vector<Fit::Observation> observations{ {0,7}, {1,4}, {2,9} };
    const auto r = Fit::solve(tree, observations);
    assert(r && r->cost == 5);
    assert(r->labels[0] == 2 && r->labels[1] == 4 && r->labels[2] == 9);
}
~~~

## 計測

変換後の観測値・上下限を候補にする全ラベルDP（候補数を $D$ として $O((N+K)D)$）と比較した。全ラベルDPは費用のみ、ヒープ版はラベルも復元し、両者の費用の一致とラベルの実行可能性を確認した。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。

| 入力 | 頂点数 | 観測数 | 全ラベルDP | ヒープ |
| --- | ---: | ---: | ---: | ---: |
| 分岐のある木、観測値が広く分布 | 7,500 | 15,000 | 845.40 | 1.14 |
| 長い鎖、増分・重みあり | 4,200 | 4,200 | 69.16 | 0.35 |
| 全観測値が同じ | 40,000 | 40,000 | 4.23 | 1.95 |
| 小規模 | 24 | 24 | 0.0045 | 0.0015 |

同じ観測値ばかりだと候補数が少なくなり、差は小さい。計測用コードは `benchmarks/forest_isotonic_regression.cpp`。

## 参考

- [Pardalos・Xue, Algorithms for a class of isotonic regression problems](https://asu.elsevierpure.com/en/publications/algorithms-for-a-class-of-isotonic-regression-problems/)
- [Stout, Isotonic Median Regression, §3.1](https://web.eecs.umich.edu/~qstout/pap/L1IsoReg.pdf)

上記は根付き木の $L_1$ 単調回帰について。この実装では非対称な重み、整数の上下限、親子間の必要増分も扱う。
