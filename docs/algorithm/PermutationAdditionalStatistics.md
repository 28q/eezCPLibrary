---
title: 置換合成列・部分列・窓の数え上げ統計
documentation_of: ../../daily/algorithm/PermutationAdditionalStatistics.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdditionalStatistics.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(inversion_count_dyadic_product_permutations({3,1},{0,1})==4);
    assert(count_full_sum_windows_in_lex_concatenation(3)==9);
    assert(count_forbidden_cyclic_block_concatenations(3,{})==7);
    assert(sum_disjoint_permutation_window_packing(2,2)==2);
}
~~~

<a id="inversions-of-dyadic-product-permutations"></a>

## 奇数置換と2冪置換の直積展開列の転倒数

奇数1,3,…,2N−1の置換 P と0,…,K−1の置換 Q が与えられる。各i,jに対して長さNKの列 A[iK+j]=P[i]·2^Q[j] を作るときの転倒数を求める。

`inversion_count_dyadic_product_permutations(p,q)`：転倒数 mod 998244353。巨大な展開列を作らない。

同ブロック内の転倒数はQの転倒数をN倍。異なるブロックの比較では指数差dだけが問題で、各dの組数は $K-\lvert d\rvert$。dが小さい範囲は現在値を2の冪でスケーリングした閾値でBIT照会し、十分大きいdは大小が確定するので三角数でまとめる。時間 $O(K\log K+N\log^2N)$、空間 $O(N+K)$。[CF1917 D](https://codeforces.com/problemset/problem/1917/D)。

<a id="count-full-sum-windows-in-lex-permutation-concatenation"></a>

## 全辞書順置換の連結中で標準置換総和と等しい窓個数

1,…,N の全置換を辞書順に連結した巨大列のうち、長さNの連続区間の和が N(N+1)/2 となるものを数える。

`count_full_sum_windows_in_lex_concatenation(n,mod=998244353)`：個数 mod。長さn!Nの列は生成しない。

各完結ブロックは必ず条件を満たす。隣接辞書順置換を跨る窓が等和なのは、境界の両接頭辞が最初の相違より前にある場合のみ（next_permutationで入れ替える降順・昇順接尾辞の部分和差より）。同じ先頭t項の各グループサイズは $(N-t)!$ なので、内部境界数を足すと答えは $NN!-\sum_{s=1}^{N-1}N!/s!$。時間 $O(N)$、追加空間 $O(1)$。[CF1091 D](https://codeforces.com/problemset/problem/1091/D)。

<a id="count-concatenated-cyclic-permutation-blocks"></a>

## 循環置換ブロック連結の位置禁止条件下で相異列数

任意の正整数sに対して1,…,sの循環回転列を末尾に連結できる。最終長Nで各禁止位置・値条件に従う相異列の個数を数える。

`count_forbidden_cyclic_block_concatenations(n,forbidden,limit=100)`：個数 mod 998244353。禁止対は0始まり位置と1始まり値。既定N≤100。

1始まりブロックの直後が次の連続値で始まる回転ブロックなら、先頭の増加runを延長して同じ列を表現できる。これを禁止する最長増加runによる一意分解を採用する。前ブロックが回転なしだった場合の長さ別個数を保持し、新回転の開始値rに対して前長r−1の曖昧な遷移のみ除外する。全長・回転・禁止制約を直接検査するDP。時間 $O(N^4+M)$、空間 $O(N^2)$。[CF2124 F1](https://codeforces.com/problemset/problem/2124/F1)。

<a id="count-permutation-index-product-divisibility-pairs"></a>

## 値の積が添字の積で割り切れる対の個数

1始まりの添字と値を持つ置換 P に対して i<j かつ i·j が P[i]·P[j] を割り切る添字対数を求める。

`count_permutation_index_product_divisibility_pairs(p)`：64ビットの個数。APIの置換値0始まり。

各分数 $P_i/i$ を既約 $a_i/b_i$ に直すと条件は $b_i\mid a_j$ かつ $b_j\mid a_i$。各iで分子の全約数dを列挙してキー $(b_i,d)$ を数え、逆キーとの積を足す。同じキーは組合せで数える。分子の約数列挙総数は元置換値の約数総数以下。最小素因数表とソートを使用し、時間 $O(N\log^2N)$、空間 $O(N\log N)$。[CF1986 G1](https://codeforces.com/problemset/problem/1986/G1)、[CF1986 G2](https://codeforces.com/problemset/problem/1986/G2)。

<a id="count-value-sum-intervals-allowing-permutation-sort"></a>

## 値和が区間内の交換で整列できる全閾値対数

1,…,N の置換に対して L≤x+y≤R を満たす異なる2値 x,y だけ交換できる。1≤L≤R≤2N のうち昇順整列できる閾値対を数える。

`count_value_sum_ranges_allowing_sort(p)`：個数（64ビット）。置換値はAPIでは0始まり。

L<Rなら、動ける値の領域 $[\max(1,L-N),\min(N,R-1)]$ は連結になる。隣接する2値は共通の交換相手（または直接辺）を持つためで、その他は孤立。よって未正位置の全値をこの領域に含む閾値対を数える。L=Rでは補数との1辺だけなので、未正位置の対応値和が全て等しい場合だけ1個追加する。時間・空間 $O(N)$。[CF1973 E](https://codeforces.com/problemset/problem/1973/E)。

<a id="count-binary-single-shuffle-with-exact-ones"></a>

## 1をK個含む一区間を自由整列して得られる相異二値列数

二値列 A に対し、1をちょうどK個含む連続区間を1つ選んで高々1回自由に並べ替えられる。相異なる結果列を数える。

`count_binary_shuffle_exactly_k_ones(a,k)`：個数 mod 998244353。K=0または該当区間なしでは1。

1の連続するK個の選択ごとに、前後の次の1に挟まれた最大区間だけを考えれば全結果を覆う。各区間ではK個の1の配置数（二項係数）。隣の最大区間との共通結果は重なり区間のK−1個の1の自由配置だけ。より離れた区間との共通集合は間の区間にも含まれるので、走査中に直前との共通個数のみ引く。時間・空間 $O(N)$。[CF1622 D](https://codeforces.com/problemset/problem/1622/D)。

<a id="count-subsequences-partitionable-into-two-increasing-rails"></a>

## 2非減少部分列へ分割できる部分列の個数

整数列 A の各部分列を、2本の非減少部分列に分割可能か判定し、そのような添字部分列を数える（空も含む）。

`count_two_monotone_rail_subsequences(a,limit=3000)`：個数 mod 1000000007。既定N≤3000、上限5000。

2非減少列に分けられることは厳密減少3部分列を含まないことと同値。選択値vは2本の末尾のうちv以下で最大のものに入れる貪欲法が正しいので、この末尾2値を昇順でDP状態とする。座標圧縮し行・列ごとのBITに状態個数を保持すると、追加時に変わる行1本・列1本へ合計を一括計算できる。種類数Mとして時間 $O(NM\log M)$、空間 $O(M^2)$。[CF2143 D1](https://codeforces.com/problemset/problem/2143/D1)、[CF2143 D2](https://codeforces.com/problemset/problem/2143/D2)。

<a id="sum-disjoint-permutation-window-packing-over-all-words"></a>

## 全 K 値列における重ならない長さ K の順列区間最大数の総和

長さN、値1,…,Kの全整数列について、1,…,Kの置換である長さK区間を互いに重ならないように最大個数選ぶ。その最大個数の全列総和を求める。

`sum_disjoint_permutation_window_packing(n,k,limit=4000)`：総和 mod 998244353。既定N≤4000。

同長の良区間を最大個数選ぶには左から最も早く終了する区間を貪欲に取る。直前の選択後の相異値接尾辞長を状態jとして、既出j種類を追加する場合には新長1,…,jが各1通り、残りK−j種類は長さj+1。Kに達したら得点1加算して状態0に戻す。各状態の列数と得点総和をDPし、既出遷移を接尾辞和でまとめる。時間 $O(NK)$、空間 $O(K)$。[CF1861 E](https://codeforces.com/problemset/problem/1861/E)。

<a id="count-lex-inversion-order-disagreeing-permutation-pairs"></a>

## 辞書順と転倒数の大小関係が反対になる置換対数

長さNの置換2つ P,Q に対し、Pが辞書順でQより小さく、転倒数はPの方が厳密に大きい順序付き組数を求める。

`count_abnormal_permutation_pairs(n,mod,limit=50)`：個数 mod。合成数も可。既定N≤50、上限100。

共通接頭辞までの転倒寄与は両者で等しい。残りm値の最初の相対順位差をd>0とすると、その先頭の転倒差を打ち消す条件は残りm−1値の転倒数差がdを超えること。相対順位差dの選択はm−d通り。転倒数分布をMahonian DPで作って接頭辞和から転倒数差条件を数え、共通接頭辞の順序数を掛ける。時間 $O(N^4)$、空間 $O(N^2)$。[CF1542 E1](https://codeforces.com/problemset/problem/1542/E1)。

<a id="sum-consecutive-value-subsegments-over-all-permutations"></a>

## 全置換の値域連続区間の個数総和

長さNの全置換について、非空区間[l,r) 内の最大値−最小値が r−l−1 となる区間を数え、その総和を求める。

`sum_framed_segments_over_permutations(n,mod)`：総和 mod。合成数も可。

長さkの相異値区間が条件を満たすのは、その値集合が連続k値である場合。位置区間と値区間はそれぞれN−k+1通り、選んだ値内の順序はk!、残りは(N−k)!。全kについて $(N-k+1)^2k!(N-k)!$ を加算する。時間・空間 $O(N)$。[CF1284 C](https://codeforces.com/problemset/problem/1284/C)。
