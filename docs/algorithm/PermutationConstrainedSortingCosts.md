---
title: 隣接マーカー付き再挿入・二群の値分離・区間ソート費用
documentation_of: ../../daily/algorithm/PermutationConstrainedSortingCosts.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstrainedSortingCosts.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(minimum_marker_guarded_relocation_counts({2,0,1})==std::vector<int>({1,1,1}));
    auto s=minimum_weighted_permutation_separation({2,0,1},{7,1,4});
    assert(s.cost==4);
    assert(minimum_quadratic_prefix_suffix_sort({1,0}).cost==4);
}
~~~

<a id="minimum-relocations-with-inserted-marker-budgets"></a>

## 指定マーカーの隣接要素のみを再挿入する最小整列回数

置換 P に対し、K個までの固定マーカーを任意位置に挿入できる。マーカーに隣接した値のみを任意位置へ再挿入し、最後はマーカーを捨てて整列する。全K=1,…,Nについて最小移動数を求める。

`minimum_marker_guarded_relocation_counts(p,limit=2000)`：各Kの最小移動数。既定N≤2000、上限4000。

移動しない値は増加部分列でなければならない。元の連続した移動対象runは未移動値の間にあり、各runから取り出すためには少なくとも1個のマーカーが必要。逆にrun内に1個置けば全部移動できる。末尾位置と削除run数のDPにおいて、直前の保持位置との隣接遷移は無料、離れた増加遷移はrun数1増加。後者の最大値を配列状BITで値ごとに求める。時間 $O(N^2\log N)$、空間 $O(N^2)$。[CF1839 D](https://codeforces.com/problemset/problem/1839/D)。

<a id="weighted-two-group-permutation-separation"></a>

## 接頭辞・接尾辞の二群を値で分離する最小移動費用

置換 P を非空の接頭辞・接尾辞の2群に分けた後、各項を指定費用で他方へ移せる。最終的に左群の全値が右群の全値より小さい状態へする最小費用を求める（最終一方空も可）。

`minimum_weighted_permutation_separation(p,weight)`：最小費用、初期切断境界、最終左群の値個数。

最終左群の値を $0,\ldots,k-1$ に固定する。初期切断候補すべての現在費用を区間木に載せ、kを増やすと値kの位置より左の切断は費用を加算、右の切断は減算する。この一括更新と最小値・最小位置を保持して全kを走査。時間 $O(N\log N)$、空間 $O(N)$。[CF1295 E](https://codeforces.com/problemset/problem/1295/E)。

<a id="minimum-quadratic-cost-one-prefix-one-suffix-sort"></a>

## 接頭辞・接尾辞ソートを各高々一度使う最小二乗費用

整数列 A を長さLの接頭辞・接尾辞ソートで整列する。各種類は高々1回、費用はソート長の二乗。実行順序と長さを選んで総費用を最小化する。

`minimum_quadratic_prefix_suffix_sort(a)`：最小費用、接頭辞・接尾辞長（0なら省略）と実行順。

安定順位に置換化し、先に接頭辞長Lを整列したとき、冒頭から正しい最大範囲を調べる。先頭L項に含まれる最小の欠損順位mexまでは一致し、mex=Lなら以降元から正しい項も延長できる。残る接尾辞だけを整列する最小長が決まるので、全Lを走査する。逆順の操作は順位と添字をともに反転して同じ方法。時間 $O(N\log N)$、空間 $O(N)$。[CF2041 M](https://codeforces.com/problemset/problem/2041/M)。
