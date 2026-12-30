---
title: 置換の合同・可換制約と特殊構成
documentation_of: ../../daily/algorithm/PermutationConstraintCompletion.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstraintCompletion.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto q=complete_commuting_permutation({1,0,2},{-1,-1,2});
    assert(q && *q==std::vector<int>({0,1,2}));
    assert(count_permutations_from_cut_maxima({1,1})==2);
    assert(permutation_with_distinct_prefix_residues(4));
}
~~~

<a id="count-permutations-from-cut-min-maxima"></a>

## 全切断で左右最大の小さい方を指定した置換数

長さ N−1 の指定列 A が与えられる。各隣接境界で置換 P の左右を分け、両側最大値のうち小さい方が A[i] となる置換の個数を求める。

`count_permutations_from_cut_maxima(cuts)`：個数 mod 998244353。置換値とA[i]は0始まり。

全最大値 $N-1$ の位置より左側は接頭辞最大、右側は接尾辞最大になる。第二最大値 $N-2$ の現れる指定値区間は最大値位置を跨げないので、最大位置候補はその両端の高々2個。候補ごとに記録更新値を固定し、残る各位置は上限以下の未使用値から選ぶ。上限昇順で選択肢数を掛ければ個数が決まる。上限頻度を配列で処理するため時間・空間 $O(N)$。[CF2249 B](https://codeforces.com/problemset/problem/2249/B)。

<a id="complete-commuting-partial-permutation"></a>

## 指定置換と可換になる欠損置換の辞書順最小補完

長さ N の置換 P と、未指定を−1とした部分置換 B が与えられる。全位置で P[B[i]]=B[P[i]] を満たす辞書順最小の完全置換 B を求める。

`complete_commuting_permutation(p,b)`：最小の補完例、または nullopt。

可換性によりPの同じサイクルに属する全位置は、同長の像サイクルと1つの循環オフセットで写される。指定された1点から像サイクル・オフセットを強制し、衝突を検査する。残りのサイクルは最小添字の順に、同長未使用像の最小値を対応させるのが辞書順最小。時間 $O(N\log N)$、空間 $O(N)$。[CF2237 E](https://codeforces.com/problemset/problem/2237/E)。

<a id="least-permutation-by-coupled-quartet-swaps"></a>

## 隣接4項の前後ペアを同時交換する辞書最小置換

置換 P の任意連続4項 (a,b,c,d) を (c,d,a,b) に交換できる。この操作を繰り返して得られる辞書順最小置換を求める。

`least_quartet_swap_permutation(p)`：辞書順最小の到達置換。N<4では元列。

添字偶奇ごとの値集合は不変で、2個の転置を同時に行うから全置換偶奇も保存される。各偶奇列の隣接転置の対を生成でき、その組合せから偶置換部分と両側1転置を生成するため、この2条件が十分。偶奇列を別々にソートし、全相対置換の偶奇が合わなければ辞書順への影響が最小の末尾側距離2ペアを交換する。時間 $O(N\log N)$、空間 $O(N)$。[CF2101 B](https://codeforces.com/problemset/problem/2101/B)。

<a id="repair-permutation-after-progressive-erasure"></a>

## 順列の欠損位置を増やすとき P[i]←i で復元する最小回数

元置換 P と消失添字列が与えられる。各接頭辞の指定位置の値を欠損とし、位置 i に値 i を書く操作だけで任意の置換に戻す最小回数を求める。

`repair_counts_for_permutation_erasures(p,erasures)`：各消失クエリ後の最小書込数。消失は永続だが復元は独立。

欠損位置 i は必ず書き直す必要がある。i を書くと元の i の値を持つ位置も矛盾を避けるために書き直すことになり、同じ置換サイクル全体が強制される。その和が最小書込数で、影響したサイクルを初回だけ加算する。時間 $O(N+Q)$、空間 $O(N+Q)$。[CF2086 C](https://codeforces.com/problemset/problem/2086/C)。

<a id="sort-two-rows-by-crossed-double-column-swaps"></a>

## 2列の交差した二重交換で両列を整列

長さ N の2列 A,B の全2N値は相異なる。異なる2列番号 i,j を選び A[i]↔B[j] と B[i]↔A[j] を同時交換する。両列を昇順にできるか求める。

`sort_two_rows_by_crossed_column_swaps(a,b)`：可否と到達可能な整列済み2列。個々の操作列は返さない。

各列の2値は組のまま移動し、列交換時に両方の向きが反転する。N≥3なら3交換の共役で純粋な列交換を作れ、さらに任意2列の向きだけを反転できる。必要十分条件は向きの反転回数が偶数。組を小さい値順に並べ、大きい値も増加していなければ不可。隣接組の値区間が重なる場合は向きが同じに強制されるため、奇数長の重なり連結区間があれば向き偶奇を調整できる。N≤2は直接判定。時間 $O(N\log N)$、空間 $O(N)$。[CF2060 G](https://codeforces.com/problemset/problem/2060/G)。

<a id="kth-permutation-maximizing-subarray-minima-sum"></a>

## 全区間最小値総和を最大にするK番目の置換

長さ N の全置換について、全非空連続区間の最小値を足した総和が最大となる置換の辞書順 K 番目を求める。

`kth_max_subarray_minima_permutation(n,rank)`：1始まり順位に対応する置換、または範囲外の nullopt。

最小値を内部に置くと、その値が区間最小となる区間数が端に置くより多い。従って最大化解では最小値が端にあり、残りにも同じ条件が再帰的に成立する（値閾値以上の全区間数を足し上げても示せる）。長さmで候補数は $2^{m-1}$、最小値を左端に置く解が辞書順で先なので順位を減らしながら左右を構成する。時間・空間 $O(N)$。[CF2040 C](https://codeforces.com/problemset/problem/2040/C)。

<a id="harmonious-distinct-permutations-with-equal-column-sums"></a>

## 各列の和が等しいK個の相異なる置換を構成

N,K が与えられる。長さ N の1始まり置換を相異なる K 個選び、どの位置でも K 個の値の和が同じになるように構成する。

`harmonious_distinct_permutations(n,k,output_limit=1000000)`：K個の置換、または nullopt。出力総項数は output_limit 以下。

偶数Kなら各置換と値の補数置換のペアを選べばよい。奇数KはNも奇数で、N>1ならK=1とK=N!−1を除く必要がある。長さ奇数の等和3置換を循環した2置換と残りの値和で構成し、残りはその3個・補数を除いたペアで補える。時間・空間 $O(NK)$（出力がこの大きさ）。[CF2034 E](https://codeforces.com/problemset/problem/2034/E)。

<a id="construct-permutation-for-exact-local-maximum-erosion-rounds"></a>

## 隣接の局所最大だけ残し指定回数で1項になる置換

置換の各項を同時に検査し、存在する全隣接項より大きい局所最大のみ残す。長さ1になるまで正確に K 回かかる長さ N の置換を求める。

`permutation_for_exact_peak_erosion_rounds(n,k)`：構成例または nullopt。K=0はN=1のみ。

1ラウンドで残れる項は高々 $\lceil N/2\rceil$ 個なので、K≥1では $N\ge 2^{K-1}+1$ が必要。K−1回に要する最小長さの達成列を高い値で表し、その間に低い値を挟み、余った低い値は末尾へ降順に置くと最初のラウンドで高い値だけが残る。再帰の長さは半減するため時間・空間 $O(N)$。[CF1958 E](https://codeforces.com/problemset/problem/1958/E)。

<a id="construct-permutation-with-prescribed-composition-inversions"></a>

## 置換と合成置換の転倒数和が指定値になる置換

置換 P と非負整数 K に対し、Q と列 R[i]=Q[P[i]] の両転倒数の和が K になる置換 Q を求める。

`permutation_for_composite_inversion_sum(p,k)`：具体例、または nullopt。

値対の順序が P で逆転していると常に寄与1、同順序ならQの順序選択に応じて0または2。そのため目標は $\mathrm{inv}(P)$ 以上、$N(N-1)-\mathrm{inv}(P)$ 以下で差が偶数であることが必要。Qラベルの並びを昇順から降順へ順次隣接転置すれば、同順序の交差を1組ずつ増やし全目標を実現できる。各値についてBITで一括交差数を求め、最後の部分だけ動かしQの逆写像を構成。時間 $O(N\log N)$、空間 $O(N)$。[CF1951 F](https://codeforces.com/problemset/problem/1951/F)。

<a id="construct-permutation-with-distinct-modular-prefix-sums"></a>

## 全接頭辞剰余和が相異なる置換を構成

N が与えられる。1,…,N の置換 P の N 個の非空接頭辞和を mod N で取ると全て相異なるような置換を求める。

`permutation_with_distinct_prefix_residues(n)`：1始まり構成例、または nullopt。

値Nは加えても剰余を変えないため、先頭にしか置けない。奇数N>1では全和の剰余も0になって矛盾。偶数Nなら N を先頭に置き、残りを奇数昇順の項と偶数降順の項を交互に並べると、接頭辞剰余は0,1,N−1,2,N−2,…となり全種類を覆う。時間・空間 $O(N)$。[CF1822 D](https://codeforces.com/problemset/problem/1822/D)。
