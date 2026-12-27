---
title: 転倒数分布・制約付き比較交換の数え上げ
documentation_of: ../../daily/algorithm/PermutationInversionProfiles.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationInversionProfiles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto v=inversion_profile_by_value_shifts({2,0,1},3);
    assert(v==std::vector<std::uint64_t>({2,0,2}));
    assert(count_distinct_fixed_window_sorts({2,1,0},2)==2);
    assert(count_optimal_first_arbitrary_swaps({1,2,0})==3);
}
~~~

<a id="inversions-after-all-value-modular-shifts"></a>

## 値の剰余平行移動ごとの転倒数

長さ N の剰余列 A と法 M が与えられる。各 k=0,…,M−1 に対し値を一括で (A[i]+k) mod M に置き換えた列の転倒数を求める。

`inversion_profile_by_value_shifts(a,modulus)`：各シフトの転倒数（64ビット）。

1シフトごとに現在最大の値が全て最小へ移る。同じ値同士の転倒数は変化しないため、その値の元位置集合を $I$ とすると変化量は $2\sum_{i\in I}i-(N-1)\lvert I\rvert$。初期転倒数をBITで求め、値の頻度と位置和を使って更新する。時間 $O(N\log M+M)$、空間 $O(M)$。[ABC396 F](https://atcoder.jp/contests/abc396/tasks/abc396_f)。

<a id="count-distinct-single-window-sort-results"></a>

## 一度の固定幅窓ソート後の相異結果数

置換 P に対し、長さ K の連続区間を1つ選んでちょうど1回昇順ソートする。結果としてあり得る相異なる置換の個数を求める。

`count_distinct_fixed_window_sorts(p,k)`：相異結果数。

隣接する窓をソートした結果が一致するのは、2窓の和集合内で取り除く左端が最小、追加される右端が最大の場合。変更が起きる窓の等価類は左端の連続区間になり、元列がそのまま得られる窓だけは離れていてもまとめて1種類に数える。単調キューで極値、下降隣接境界数で整列済み判定を維持する。時間 $O(N)$、空間 $O(K)$。[AGC038 B](https://atcoder.jp/contests/agc038/tasks/agc038_b)。

<a id="sum-inversions-after-optional-swap-schedule"></a>

## 選択交換列全体で転倒数総和

整数列 A と Q 個の指定位置対が与えられる。順に各指定交換を実行するかスキップする全 2^Q 通りについて最終列の転倒数総和を求める。

`summed_inversions_after_optional_swaps(a,swaps,limit=3000)`：総和 mod 1000000007。重複値を扱う。既定 N≤3000。

全選択を一様確率とし、$p_{ij}=\Pr(A_i>A_j)$ を行列に保持する。交換 $(x,y)$ を確率1/2で選ぶと $x,y$ に関係する行・列を平均するだけで各比較の周辺確率が更新される。独立性を仮定せず期待値の線形性で転倒数期待値を足し、$2^Q$ を掛ける。時間 $O(N^2+NQ)$、空間 $O(N^2)$。[AGC030 D](https://atcoder.jp/contests/agc030/tasks/agc030_d)。

<a id="sum-inversions-with-position-upper-bounds"></a>

## 各位置上限を満たす置換の転倒数総和

各位置の上限 A[i] が与えられる。1,…,N の置換 P のうち全位置で P[i]≤A[i] を満たすものについて転倒数の総和を求める。

`summed_inversions_under_upper_bounds(upper)`：総和 mod 1000000007。A[i] の許容範囲は0,…,N。

値 $v$ を大きい順に未使用の許可位置へ割り当てると毎段階の選択肢数 $c_v$ は固定され、全候補数はその積。上限 $a>b$ の2位置に関し、上限が大きい位置が $b$ を超えた段階を生き残る確率は $s=\prod_{b<v\le a}(c_v-1)/c_v$ である。生存しなければ大上限の値が必ず大きく、生存後の大小は半々。積が0になる境界で区切り、各区間内の接頭辞積と逆積をBITに載せて先行位置の寄与を加算する。時間 $O(N\log N)$、空間 $O(N)$。[AGC023 E](https://atcoder.jp/contests/agc023/tasks/agc023_e)。

<a id="maximum-single-use-distant-inversion-swaps"></a>

## 距離制約と交換一度限りの最大逆転交換

置換 P の逆転対 i<j で j−i≥K を満たす場合にだけ交換できる。各位置対は高々1回しか選べない。この条件で操作数を最大にする手順を求める。

`maximum_single_use_distant_inversion_swaps(p,gap,limit=5000)`：最大操作数を達成する交換列。既定 N≤5000。

逆置換 $Q$ の $i<j,\ Q_i-Q_j\ge K$ を満たす組数は、どの許可交換でも少なくとも1減る。左から $x$ を処理し、前方で $Q_i-Q_x\ge K$ の位置を列挙する。これらを後ろから連続して $Q$ 内で交換すると毎回その組数がちょうど1減り、元の交換位置対を再使用しない。この手順で下界を全て消せるので組数が最大操作数。時間 $O(N^2)$、空間 $O(N+T)$（出力数 $T$）。[ARC180 B](https://atcoder.jp/contests/arc180/tasks/arc180_b)。

<a id="count-optimal-first-arbitrary-swaps"></a>

## 最小任意交換整列の初手にできる交換個数

置換 P を任意2位置の交換で最小手数で昇順にする。その最短手順の初手となり得る相異なる位置対を数える。

`count_optimal_first_arbitrary_swaps(p)`：候補数（64ビット）。整列済みなら0。

最短整列操作数は $N-C$（$C$ はサイクル数）。1回でこれを1減らすのは同じサイクル内の2位置を交換してサイクルを分割するときに限る。各サイクル長 $L$ から $\binom L2$ を加算する。全手順の数え上げではなく最初の選択肢の個数。時間・空間 $O(N)$。[ABC436 E](https://atcoder.jp/contests/abc436/tasks/abc436_e)。

<a id="count-odd-inversions-under-monotone-bounds"></a>

## 非減少上限の各項範囲内で奇数転倒数になる列数

非減少正整数列 A に対して、1≤B[i]≤A[i] を満たす整数列 B のうち転倒数が奇数のものを数える。

`count_odd_inversion_arrays(upper)`：個数 mod 998244353。各項上限は同じでなくてよい。

偶数個数−奇数個数を $X_i$（長さ $i$ の接頭辞制約）とする。末尾2値が相異なり双方とも小さい上限以下なら交換で符号が打ち消し合う。同値なら両者の削除は偶奇を変えず、大きい上限だけで許される最終値なら接頭辞の最大値。よって $X_i=(A_i-A_{i-1})X_{i-1}+A_{i-1}X_{i-2}$。全列数との差を2で割る。時間 $O(N)$、追加空間 $O(1)$（入力コピーを除く）。[ARC231 E](https://atcoder.jp/contests/arc231/tasks/arc231_e)。
