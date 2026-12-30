---
title: 明示コード・森林交換順・区間反転整列
documentation_of: ../../daily/algorithm/PermutationExplicitSwapSchedules.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationExplicitSwapSchedules.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p=bounded_reversal_sort_plan({1,2,0,3}); assert(p.size()<=4);
    auto s=all_pair_swaps_return_plan(4); assert(s && s->size()==6);
    assert(first_hit_under_permutation_or_inverse({1,2,3,0},{2,3,0,1},2));
}
~~~

<a id="bounded-segment-reversal-permutation-sort-plan"></a>

## 高々N区間反転で置換整列手順

置換Pに対して任意の連続区間を反転できる。高々N回で恒等置換にする実操作列を求める。

`bounded_reversal_sort_plan(p)`：半開区間の反転列。最小回数は要求しない。

小さい値から順に現在位置を求め、確定済み接頭部の次位置からその値までを反転すれば、次の値が確定する。位置を求める操作と区間反転を、各値のノード参照と親を持つ遅延反転つきimplicit splayで管理する。反転回数≤N、時間は償却 $O(N\log N)$、空間 $O(N)$。[CSES 2075](https://cses.fi/problemset/task/2075)。

<a id="recover-forest-swap-execution-order"></a>

## 最少交換の森林辺集合から実行順復元

置換Pと、恒等へ最少任意交換で整列する位置対集合（順序は不明）が与えられる。各位置対を1回ずつ使って整列する順序を求める。

`order_forest_swaps_to_sort(p,edges)`：使用辺IDの順序または nullopt。

最少交換列では、各交換がサイクルを分割するため、使用辺の無向グラフは森林である。各トークンは元位置から正位置への木の唯一の道を通る必要があり、辺は各1回交換なので実行順には道上の連続辺の先行制約がある。全トークンの経路辺数は使用辺の2倍でなければならない（超過したら不可）。制約をDAGソートし、順序どおり交換して整列を再確認する。時間・空間 $O(N+M)$。[CF1682 E](https://codeforces.com/problemset/problem/1682/E)。

<a id="permutation-from-greedy-unused-larger-position-code"></a>

## 未選択位置のうち P[j]>P[i] を満たす最小 j から順列を復元

位置iを昇順に処理し、その時点で未マークかつP[j]>P[i]である位置jの最小を記録してjをマークする（無ければ−1）。この全記録が与えられ、整合する置換を求める。

`permutation_from_greedy_unused_larger_code(code)`：整合する置換または nullopt。N≤200000。

記録j≥0ならP[i]<P[j]と、その時点の未マークかつj未満の他位置の値がすべてP[i]未満という順序制約が必要十分。−1なら全未マークの他位置がP[i]未満。未マーク位置集合を永続区間木の版で表し、区間内の各葉→補助節を介する有向辺で、区間から位置iへの順序制約をO(log N)本に圧縮する。全制約のトポロジカル順で本来の位置に順位を割り当てる。時間・空間 $O(N\log N)$。[CF798 E](https://codeforces.com/problemset/problem/798/E)。

<a id="first-hit-target-under-permutation-and-inverse-powers"></a>

## 置換と逆置換のみで指定時刻に初到達判定

恒等から始め、各手で固定置換Qかその逆置換を適用する。ちょうどK手目で指定置換Sに初到達する手順が存在するか求める。

`first_hit_under_permutation_or_inverse(q,target,k)`：可否（初期時刻に一致ならK=0のみ）。K≤10^6。

いずれの操作列もQの整数冪であり、指数は±1歩の整数直線上の歩行。0から左右に最初にSへ着く距離をK回以内だけ計算する。初到達するにはその距離d以上かつK−d偶数が必要。余剰の2歩往復を許される側は、両側の距離が共に1かつK>1の場合を除き常にある。片側ずつ最初の一致を求めて判定する。時間 $O(NK)$、空間 $O(N)$。[CF251 B](https://codeforces.com/problemset/problem/251/B)。

<a id="all-position-pair-swaps-once-return-plan"></a>

## 全位置対交換を1回ずつ行い恒等へ戻る構成

長さNの任意列に対して全2位置対(i,j)の交換をそれぞれちょうど1回する順序で、全位置が元に戻るようにできるかを求める。

`all_pair_swaps_return_plan(n)`：全交換順序または nullopt。N≤4000。

全交換数N(N−1)/2が偶数でなければ恒等に戻れないので、N mod 4 が0か1の場合だけ可能。4位置ごとの組を作り、組内は固定6手、余り1位置があれば各組と余りで固定10手（5頂点全辺）を用いる。異なる4組間は全相手を循環offset 0,1,3,2の順で4回完全マッチングする。各組内の局所計画と組間の16交換はいずれも恒等に戻り、全ての辺を過不足なく覆う。時間・出力空間 $O(N^2)$。[CF804 E](https://codeforces.com/problemset/problem/804/E)。
