---
title: 置換の反復・順位・区間整列の照会
documentation_of: ../../daily/algorithm/PermutationOrderQueries.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationOrderQueries.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p = minimum_fixed_permutation_orbit({1,2,0},{2,0,1});
    assert(p.values==std::vector<int>({0,1,2}));
    RankedSingleSwapIndex idx({1,0,2});
    assert(idx.kth(0)==Swap(0,1));
}
~~~

<a id="least-fixed-permutation-repetition"></a>

## 指定位置置換の反復で辞書順最小

位置の置換 P と値の置換 A が与えられる。全位置を同時に A[i]←A[P[i]] とする同じ操作の反復により得られる辞書順最小の列を求める。

`minimum_fixed_permutation_orbit(p,values)`：辞書順最小列 values と各サイクルの最小添字・共通反復数のその長さでの剰余 shift_by_cycle_minimum。

最初に未確定の位置を含むサイクルを小さい添字順に処理する。長さ $L$ のサイクル内の移動量は全体の反復数 $T$ の $L$ における剰余。既に確定した合同条件と矛盾しない候補からその最初の位置が最小になる移動量を選ぶ。素数ごとに最大素数冪と剰余を保存すれば整合判定でき、中国剰余定理で延長可能。値が全て異なるのでその位置が決まればサイクル内の移動量も一意。時間 $O(N\log N)$、空間 $O(N)$。 [ABC371 G](https://atcoder.jp/contests/abc371/tasks/abc371_g)。

<a id="maximum-identity-prefix-composition"></a>

## 二置換積が恒等になる接頭辞の最長長

M 本の長さ N の置換が与えられる。各置換 P について、与えられたどれかの Q との積 Q[P[i]] が i に一致する最長接頭辞長を最大化する。

`maximum_identity_composition_prefixes(perms)`：各 P の最大の接頭辞長。入力総要素数の上限100000000。

条件 $Q[P_i]=i$ は $P_i=Q^{-1}_i$ と同値。全置換の逆写像を整数Trieへ入れ、各元置換を根から辿り続けられる長さを求める。時間 $O(MN\log N)$、空間 $O(MN)$。[CF1792 D](https://codeforces.com/problemset/problem/1792/D)。

<a id="largest-reverse-and-block-reorder-once"></a>

## 区間反転と外側ブロック交換で辞書順最大

置換 P に1回限り、非空区間 [l,r) を反転した後、外側の接頭辞と接尾辞を入れ替える。得られる辞書順最大の結果を求める。

`largest_single_reversed_block_reorder(p)`：最大列 values と選択半開区間 reversed。

先頭にできる最大値は元の先頭以外の最大値。従って反転区間の右端はその直前か（最大値が元の末尾なら）末尾自身に限られる。右端固定で、反転部の次項 $P_{l-1}$ と元の先頭 $P_0$ を比較し、継続した方が大きい間だけ左端を伸ばす。値が相異なるためその比較で最善が確定する。時間・空間 $O(N)$。[CF1833 D](https://codeforces.com/problemset/problem/1833/D)。

<a id="sliding-minimum-permutation-window-profile"></a>

## 全区間最小値列が順列になる区間長を列挙

値が0から N−1 の範囲の整数列が与えられる。それぞれの窓長 K で全長 K 区間の最小値を列にし、それが0から N−K の置換になるかを判定する。

`permutation_sliding_minimum_profile(a)`：ans[K−1] が各窓長の判定（K=1,…,N）。

窓長1は元列が置換か直接検査。窓長と出力長には $K+M=N+1$ の関係がある。$K,M\ge2$ で最小値がちょうど1つの窓の最小となるには、その値は唯一で列のどちらかの端に現れる必要がある。それを消して残りの値の下限を1上げ、出力長を1増やす候補を検査する。出現数と両端を管理し、次の残存最小値が必要値と一致するか調べる。時間・空間 $O(N)$。[CF1450 D](https://codeforces.com/problemset/problem/1450/D)。

<a id="move-to-front-permutation-query-ranks"></a>

## 値を先頭へ送る逐次クエリの直前順位

初期置換 0,…,N−1 と値クエリ列が与えられる。各回、指定値の現在位置を出力し、その値を取り出して先頭へ移動する。

`move_to_front_query_ranks(n,queries)`：各直前の0始まり順位 previous_ranks と最終順列 final_order。

初期列の左に Q 個の空き位置を確保し、各移動では旧位置を空に、新しい未使用位置を右から埋める。Fenwick木の現在の占有数の接頭辞和が、その値の0始まり順位。時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$。[LC1409](https://leetcode.com/problems/queries-on-a-permutation-with-key/)。

<a id="ranked-arbitrary-single-swap-index"></a>

## 任意の2添字を1回交換した結果の辞書順 K 番目

重複可能な整数列のすべての2位置 i<j を1度だけ交換した結果を多重集合として辞書順に並べる。K 番目の結果に対応する交換位置を複数回照会する。

`RankedSingleSwapIndex(a); kth(k)`：RankedSingleSwapIndex(a) の size() と kth(k)。0始まり多重順位、範囲外 nullopt。

元列を小さくする交換では、最初に変わる位置 $i$ の昇順、挿入値の昇順、同じ挿入値なら $j$ の降順。大きくする交換では $i$ の降順、挿入値の昇順、同値なら $j$ の昇順。同値交換はすべて元列になる。各 $i$ の小/大交換数をWavelet Matrixで求め累積順序を持ち、質問はグループ二分探索とsuffixのkth、同値位置表の選択で解決する。構築時間・空間 $O(N\log N)$、質問 $O(\log N)$。[ABC431 G](https://atcoder.jp/contests/abc431/tasks/abc431_g)。

<a id="track-label-under-range-sorts"></a>

## 任意区間の昇順降順ソート後の対象位置

置換 P、対象値 X、任意半開区間の昇順または降順ソートの時系列が与えられる。全ソート後の X の位置を求める。

`track_value_after_range_sorts(p,x,steps)`：X の0始まり最終位置。RangeSortStep は l,r,descending。

各値を X 未満・等しい・超過の3種類に置き換えても対象位置を失わない。連続同値の区間を順序付きmapで持ち、区間ソートは境界を分割して内部の長さを集計し、最大3区間に置換する。各ソートが新たに作る区間は高々定数個で、消される区間は合計 $O(N+Q)$。時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$、1質問の最悪時間は償却境界に従わない場合がある。[ABC237 G](https://atcoder.jp/contests/abc237/tasks/abc237_g)。

<a id="median-pyramid-permutation-construction"></a>

## 隣接3項の中央値による反復縮約の最終値を指定した順列

2N−1 個の異なる値を並べ、各段で重なる連続3項の中央値列に同時縮約する。長さ1の最終値が X になる置換を構成する。

`construct_median_pyramid(n,target)`：construct_median_pyramid(half_size,target) の0始まり置換または nullopt。

N=1 以外で最小・最大値は一意なので最初の中央値縮約で消える。内部値 X の近くの4値を中央に特定の順（X−1,X,X+1,X−2 など）で置くと、次の段の中央に X が2個隣接する。以降はその2値を含む連続3項の中央値が X となり、最終行まで中央に残る。残りは任意順、時間・空間 $O(N)$。[AGC006 B](https://atcoder.jp/contests/agc006/tasks/agc006_b)。
