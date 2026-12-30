---
title: 部分置換の補完・安定ソート操作列・転倒数集計
documentation_of: ../../daily/algorithm/PermutationWeightedCounting.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationWeightedCounting.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_partial_bubble_sweep_preimages({-1,-1,1,3})==6);
    assert(summed_distance_weighted_inversions_after_reversals({0,1},1)==1);
    assert(sum_decimal_concatenations_over_all_orders({1,2,3})==1332);
}
~~~

<a id="count-partial-one-pass-bubble-preimages"></a>

## バブルソート1パス後の一部指定結果を生む元順列数

欠損 −1 を含む長さ N の列 Q が与えられる。置換 P の左から右への隣接比較交換を1掃引した結果が Q の既知位置すべてに一致する P の個数を求める。

`count_partial_bubble_sweep_preimages(q,mod=998244353,limit=5000)`：正の法 mod での個数。既定 N≤5000。

掃引後は最大値が末尾。完全に観測された結果では、最大値を除く接頭辞記録最大の個数 R に対し元置換は $2^R$ 通り。最大値の元位置が先頭なら1通りの境界、そうでなければ直前の出力項はそれまでの最大値になり、その区間に対して同じ逆算を繰り返す。欠損付きの場合は値を降順に位置へ割り当て、既に割り当てた位置の最小 $i$ を状態とする。$i$ より左の未指定穴に値を置けば新しい記録最大で係数2、右側の空き穴の個数は既処理数と左の穴数で分かる。この和をsuffix和で集約。時間 $O(N^2)$、空間 $O(N)$。[ARC187 C](https://atcoder.jp/contests/arc187/tasks/arc187_c)。

<a id="count-minimum-pair-projections-of-partial-permutation"></a>

## 未定置換を補完した隣接ペア最小値列の種類数

欠損 −1 を含む長さ 2N の部分置換を補完し、固定隣接ペアの最小値を取って長さ N の列を作る。得られる異なる最小値列の個数を求める。

`count_partial_pair_minimum_projections(a,mod=1000000007,limit=300)`：正の法 mod での相異結果数。既定 N≤300。

全固定ペアを除いて値を降順に処理する。自由値の未消費最大値候補数 $S$ と、一方固定ペアでより小さい最小値を待つ個数 $W$ を管理する。自由値は最大値候補に回す、待つ固定ペアの最小値になる、または未使用全欠損ペアの最小値として最大値候補1つを消費する。固定値は待機するか最大値候補を消費して自分が最小値になる。最大値候補の具体的対応は結果に影響しないので数えない。全欠損ペアの消費数は処理済み自由・固定値個数と S,W から一意に復元できる。時間 $O(N^3)$、空間 $O(N^2)$。[AGC030 F](https://atcoder.jp/contests/agc030/tasks/agc030_f)。

<a id="sum-distance-weighted-inversions-after-reversals"></a>

## 任意区間反転の反復で距離重み転倒数の総和

置換 P に対し、各手で非空な任意区間を反転する。M 手の全操作列の結果について、転倒対 i<j の重み j−i を合計した値をすべて足す。

`summed_distance_weighted_inversions_after_reversals(p,steps,mod=998244353)`：正の法 mod での総和。M は64ビット。長さ1の反転も1通りに含む。

転倒が各前後境界を跨ぐ回数で数え直すと距離重み和は $\sum_i i^2-\sum_i iP_i$。座標の中心化係数 $2i-(N-1)$ は反対称である。位置 i を含む全区間反転による移動先の重み総和は中心について対称なので、反対称ベクトルに対し0。含まない反転は位置を保つ。したがって各位置の中心化係数が独立に $N(N+1)/2-(i+1)(N-i)$ の M 乗で重み付けされる。定数項も全操作列数を掛ける。偶数法でも2倍法で計算して安全に半分を取る。時間 $O(N\log M)$（Mの0手は $O(N)$）、空間 $O(N)$。 [ARC154 E](https://atcoder.jp/contests/arc154/tasks/arc154_e)。

<a id="count-random-stable-digit-sort-schedules"></a>

## 指定桁の安定ソートを M 回行って二列を一致させる操作列数

10進 K 桁以内の非負整数列 A,B に対して、M 回それぞれ任意の1桁を選び、その桁で A 全体を安定ソートする。一致する操作列の総数を求める。

`count_stable_digit_sort_schedules(a,b,k,steps,mod=998244353)`：正の法 mod での個数、1≤K≤18、全列値は10^K未満。M は64ビット。

最終的な安定ソートは、使った桁の最終出現が新しいものを優先キーとする。Bの隣接2値ごとに異なる桁集合 D と逆順になる桁を持ち、高優先桁が D に無い間は逆順桁を新たに選べない。この判定を部分集合ORのzeta変換で前計算する。残る同キー項は元順序でなければならないので同様に検査。高優先順から桁集合DPで各個数の優先順を数える。異なる j 桁を使い最終出現順が特定された長さMの列数は第二種Stirling数 $S(M,j)$、行列累乗で求める。時間 $O(N\log N+NK+K2^K+K^3\log M)$、空間 $O(N+2^K+K^2)$。[ARC158 F](https://atcoder.jp/contests/arc158/tasks/arc158_f)。

<a id="sum-inversions-after-all-subsequence-sorts"></a>

## 各部分列一回ソート結果の転倒数総和

置換 P が与えられる。すべての添字部分集合を1つずつ選び、その位置にある値だけを昇順に並べ替える。その全結果（空集合も含む）の転倒数の総和を求める。

`summed_inversions_after_all_subsequence_sorts(p,limit=200000)`：法 998244353 での総和。既定 N≤200000。

両端とも選ばれた元転倒は消え、その回数は各対につき $2^{N-2}$。選ばれていない値を境界として、その左の大値の選択数を X、右の小値を Y とすると、境界を跨ぐ転倒が $2\min(X,Y)$ 消える。左の大値個数 b、右の小値個数 c、$k=b+c$ とすると全選択でのこの減少和は $c2^k+(k-2c)S(k,c-1)-k\binom{k-1}{c-1}$、$S(k,s)=\sum_{j\le s}\binom kj$。対象外の選択自由度も掛けて足す。二項累積和は k または s の単位変更を定数時間で更新でき、Mo順の質問で求める。時間 $O(N\sqrt N+N\log N)$、空間 $O(N)$。 [ARC228 C](https://atcoder.jp/contests/arc228/tasks/arc228_c)。

<a id="count-index-value-common-divisor-pairs"></a>

## 添字対と値対双方のGCDが非自明な組数

0始まり置換 P が与えられる。i≤j で添字を1始まりに戻した対と値を1始まりに戻した対の両方が互いに素でない組数を求める。

`count_index_value_non_coprime_pairs(p,limit=200000)`：正確な64ビット個数。既定 N≤200000。

互いに素でない指示関数を $-\sum_{d>1,d\mid\gcd}\mu(d)$ によって表す。添字共通約数 d を1つずつ固定して倍数位置を訪れ、対応する値の平方自由約数 e ごとに出現数を積み上げ、同一位置対も含めた組数を $\mu(d)\mu(e)$ の符号で足す。各 d に対して触れた e だけを初期化する。平方自由約数の個数を $D(x)$ とすると時間 $O(N\log N+\sum_iD(i)D(P_i))$（式は1始まり）、空間 $O(N\log N)$。[ABC230 G](https://atcoder.jp/contests/abc230/tasks/abc230_g)。

<a id="sum-all-decimal-block-permutation-concatenations"></a>

## 整数ブロック全順序連結値の総和

非負整数のブロック列が与えられる。元の位置を区別して全 N! 通りに並べ替え、十進表記を順に連結した値の総和を求める。

`sum_decimal_concatenations_over_all_orders(a,limit=1000000)`：法 998244353 での総和。N≤1000000、ブロック値は64ビット（0も1桁）。

ブロック i の寄与は後ろに置く部分集合 T の長さシフトの積と前後の順序個数 $|T|!(N-1-|T|)!$ で重み付けされる。$w_i=10^{\mathrm{桁数}}$ と置くと母関数 $F(x)=\prod_i(1+w_ix)$ から1因子を除いた係数が必要。異なる w が D 種類なら $F'/F=\sum_w c_w w/(1+wx)$ である。小次数の分母を両辺に掛ければ全係数を O(ND) の前向き漸化式で求め、各桁群の1因子を除く係数も逐次復元できる。時間 $O(ND+D^2)$、空間 $O(N+D)$、64ビット十進値では D≤20。[ABC390 G](https://atcoder.jp/contests/abc390/tasks/abc390_g)。

<a id="count-and-balanced-split-reorders"></a>

## すべての分割で左右ANDが等しい並べ替え数

非負整数列の元の位置を区別して並べ替える。すべての非自明な接頭辞・接尾辞分割について両側のbitwise ANDが一致する並べ替えの総数を求める。

`count_balanced_and_split_reorders(a,mod=1000000007)`：正の法 mod での個数。値は64ビット非負。

全列の AND を X とすると、最初と最後を区切る分割から両端値が X であることが必要。逆に両端が X なら各分割の左右にも X が含まれ、共通 AND は必ず X。X の出現数 m に対し $m(m-1)(N-2)!$ を数えればよい。時間 $O(N)$、補助空間 $O(1)$。[CF1513 B](https://codeforces.com/problemset/problem/1513/B)。
