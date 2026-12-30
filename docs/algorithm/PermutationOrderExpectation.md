---
title: 符号付き転倒最小・操作順期待値・展開列集計
documentation_of: ../../daily/algorithm/PermutationOrderExpectation.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationOrderExpectation.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(sum_min_signed_inversions_by_fixed_label(4,1)==std::vector<std::uint32_t>({3,3,6,8}));
    assert(expected_uniform_affine_operation_order(10, { {'x',2},{'-',10} })==5);
    assert(count_permutations_with_record_position_lists(4,{0,1},{1,2,3})==3);
}
~~~

<a id="sum-minimum-signed-permutation-inversions-by-fixed-value"></a>

## 絶対値 v の位置を固定した符号付き順列の最小転倒数総和

N と位置 K に対し、絶対値が1,…,Nの置換 P の各符号を独立に選べる。各 P の最小転倒数を、P[K] の絶対値 v=1,…,N 別に全置換で合計する。

`sum_min_signed_inversions_by_fixed_label(n,k)`：各 v の総和 mod 998244353。N≤3,000,000、Kは0始まり。

絶対値 v と他の小さい値との転倒は v の符号だけに依存し、最小寄与は左右の小値個数の小さい方。位置Kに固定された値について、v−1個の位置を一様抽出したときの左右個数差をDとすると $H_v=((v-1)-E[|D|])/2$。固定値より小さいvなら v の順位は一様で平均 $F_v/v$（$F_v=\lfloor(v-1)^2/4\rfloor$）、固定値より大きければ固定された順位を除き $(F_v-H_v)/(v-1)$。超幾何分布のD=0,±1の確率を二項係数から求め、$E[|D|]$ と正負確率の差を1抽出ごとに O(1) 更新する。接頭辞・接尾辞和で全固定値の答えを計算する。時間・空間 $O(N)$。[ARC213 D](https://atcoder.jp/contests/arc213/tasks/arc213_d)。

<a id="expected-final-value-under-uniform-affine-op-order"></a>

## 加減乗除操作のランダム順期待最終値

初期整数 X と操作列（+y,−y,×y,÷y）が与えられる。全操作を一様ランダムな順序で1回ずつ適用した最終値の期待値を求める。

`expected_uniform_affine_operation_order(x,operations)`：mod 10^9+7 の期待値。除数は法で非零、操作数≤10000。

乗除を倍率の列 c とすると初期値の係数は全積。加減の1操作より後にくる倍率の個数 s は0,…,Mに一様、その集合も同サイズで一様。従って加減値の係数期待値は $\frac1{M+1}\sum_s e_s(c)/\binom{M}{s}$。基本対称式 e を下降DPで計算する。時間 $O(N+M^2)$、空間 $O(M)$（Nは全操作数、Mは乗除数）。[CF2200 G](https://codeforces.com/problemset/problem/2200/G)。

<a id="count-permutations-with-exact-record-position-lists"></a>

## 接頭辞接尾辞最大の位置集合指定置換数

順列の左からの更新最大値の位置列 L、右からの更新最大値の位置列 R（どちらも位置の昇順）が完全に与えられる。条件を満たす置換を数える。

`count_permutations_with_record_position_lists(n,prefix,suffix)`：個数 mod 10^9+7。不正な位置列は0。N≤3,000,000。

全体最大位置 t はLの最後・Rの最初に一致しなければならない。他の値を左右へ分ける方法は $\binom{N-1}{t}$。左を先頭から走査し、現在までの相対順位の新規挿入位置は更新最大なら1通り、それ以外ならそれまでに挿入した個数。右も逆向きに同様。法の下で選択数を掛ける。時間・空間 $O(N)$。[CF1946 E](https://codeforces.com/problemset/problem/1946/E)。

<a id="count-inversions-of-unfolded-ordered-dag-dfs"></a>

## 順序付きDAG展開の二値転倒数

順序付き二値辺ラベルを持つDAGが与えられる。ある頂点の各出辺についてラベルを記録し、その先を再帰的に展開する（再訪問も展開）。各開始頂点から得る列の転倒数を求める。

`unfolded_dag_binary_inversions(edges,mod)`：各頂点の0数、1数、転倒数の3成分（mod）。グラフはDAG。

列X,Yを連結したとき増える転倒数はXの1数とYの0数の積。0数・1数・転倒数をまとめたモノイドで、辺の順番を保ちながら逆トポロジカル順に再利用する。展開列そのものは生成しない。時間・空間 $O(N+M)$。[CF1866 C](https://codeforces.com/problemset/problem/1866/C)。
