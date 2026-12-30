---
title: 時系列置換の報酬最大化・GCD制約付き交換・LIS最適化
documentation_of: ../../daily/algorithm/PermutationAdversarialPaths.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdversarialPaths.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    std::vector<std::vector<int>> targets={ {1,0},{0,1} };
    assert(maximum_timed_permutation_rewards(targets,{4,5},2).reward==9);
    assert(minimax_coprime_neighbor_swap_order({2,3})==std::vector<int>({3,2}));
    assert(max_increasing_two_deque_transfers({2,1,3})==3);
}
~~~

<a id="maximize-timed-adjacent-swap-target-rewards"></a>

## 各時刻で隣接交換高々1回の目標置換一致報酬最大化

初期置換は昇順。各時刻 i で高々1隣接交換をした後、指定目標 P[i] と一致すれば報酬 C[i] を得られる。全時刻を処理して得られる最大報酬を求める。

`maximum_timed_permutation_rewards(targets,rewards,length)`：最大報酬（64ビット）と訪問目標の時刻列。0≤置換長L≤30。

訪問目標 i,j の間に許される交換数は時刻差。相対置換の転倒数以下の交換ではそこに到達できないため、転倒数≤時刻差を条件に報酬DPを行える。置換距離は最大 $D=L(L-1)/2$ なので、D以上離れた過去は接頭辞最大値でまとめ、最近のD件だけ距離を直接計算する。時間 $O(NL^4)$、空間 $O(NL)$。公式制約はL≤9で、復元は選んだ訪問時刻まで。[ARC213 A](https://atcoder.jp/contests/arc213/tasks/arc213_a)。

<a id="minimax-coprime-adjacent-swap-arrangement"></a>

## 添字の重ならない隣接対の交換で得られる辞書順最大列の最小化

正整数列 A が与えられる。先手は自由に並べ替え、後手はGCDが1の隣接2項を何度でも交換して辞書順最大化する。その最悪結果を辞書順最小にする値列を求める。

`minimax_coprime_neighbor_swap_order(a,limit=2000)`：最適双方プレイでの最終列。既定 N≤2000。

非互いに素な値のペアは相対順が不変なので無向制約グラフを作る。先手の選択はその辺の非巡回な向き付け、後手の最適解は最大値優先トポロジカル順序。各連結成分の最小頂点から値の昇順にDFSすれば、各削除後の成分で許される根を最小にする向き付けが得られる。DFS順で辺を向け、最大値優先でトポロジカルソートする。最大ラベルの絶対値Vとして時間 $O(N^2\log V+N\log N)$、空間 $O(N^2)$。[AGC010 E](https://atcoder.jp/contests/agc010/tasks/agc010_e)。

<a id="max-two-deque-end-transfers-to-increasing-order"></a>

## 両端から両端へ移す狭義増加列の最大長

整数列 A と空列 B がある。A の先頭または末尾を1項取り出し、B の先頭または末尾へ挿入できる。B を最終的に狭義増加に保てる最大操作数を求める。

`max_increasing_two_deque_transfers(a)`：最大移動数。操作列の復元は行わない。

取り出した元列左端 $l$ 個・右端 $r$ 個が可行なら、これより小さい $(l',r')$ も可行。左取得数を増やしながら、右取得数の最大境界を維持する。新しい左端値は挿入済み集合の最小未満・最大超過でなければならず、右取得列の接頭辞極値を二分探索して直前に移動可能な最大境界を求める。その後、右だけの列で次に現れる記録最小・最大は単調なので、次の各記録値を比較するだけで右へどこまで再拡張できるか決まる。時間 $O(N\log N)$、空間 $O(N)$。[ARC221 C](https://atcoder.jp/contests/arc221/tasks/arc221_c)。

<a id="min-cost-lis-under-local-inversion-thresholds"></a>

## 先行する大きい値の個数の下限制約違反と LIS 長の最適化

各位置 i の閾値 A[i]（0≤A[i]≤i）が与えられる。置換 P で、iより前のP[i]より大きい項数がA[i]未満ならその位置の費用を1とする。各目標LIS長 k=1,…,N 以上を実現する最小総費用を求める。

`minimum_lis_cost_with_inversion_thresholds(threshold)`：全LIS長についての最小違反位置数。

置換の接頭辞ごとの相対順位を用いるDPを、LIS末尾順位の変化点集合へ変換すると、違反を許さない各制約は集合から閾値以下の最大の値を除く操作になる。初期集合は $1,\ldots,N$、残る要素数が達成可能最大LIS長。各削除操作の順番は入れ替えても結果を変えず、費用を払って制約を無視するなら閾値の大きい順に無視するのが最適。従って小さい閾値から制約を追加し、費用ごとの最大LISを更新する。時間 $O(N\log N)$、空間 $O(N)$。[ARC180 E](https://atcoder.jp/contests/arc180/tasks/arc180_e)。
