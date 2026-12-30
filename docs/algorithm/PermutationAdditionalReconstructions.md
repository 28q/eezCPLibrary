---
title: ペア極値・分割履歴・循環窓復元
documentation_of: ../../daily/algorithm/PermutationAdditionalReconstructions.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdditionalReconstructions.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(least_permutation_from_disjoint_pair_extrema({0,2},true)==std::vector<int>({0,1,2,3}));
    assert(split_into_two_standard_permutations({0,1,0})==std::vector<int>({1,2}));
    assert(permutation_from_last_opposite_pointers({3,1}));
}
~~~

<a id="restore-permutation-from-disjoint-pair-extrema"></a>

## (2i,2i+1) の最小値・最大値を指定した辞書順最小順列

N 個の指定値 B が与えられる。長さ2Nの置換で各離散ペア (P[2i],P[2i+1]) の最小値（または最大値）が B[i] となる辞書順最小置換を求める。

`least_permutation_from_disjoint_pair_extrema(b,minimum)`：具体例または nullopt。minimum=true なら最小値指定、falseなら最大値指定。

辞書順最小なら各ペア内は昇順。指定済み極値を除いた残り値を順序付き集合に入れる。最小値指定は左から順に上限なしの最小な大きい値を選ぶ。最大値指定は右から順に最大な小さい値を割り当てることで前方のために小さい候補を残す。いずれも交換法で他の可行解より辞書順が悪くない。時間 $O(N\log N)$、空間 $O(N)$。[CF1315 C](https://codeforces.com/problemset/problem/1315/C)、[CF1759 G](https://codeforces.com/problemset/problem/1759/G)。

<a id="construct-permutation-with-neighbor-gaps-two-to-four"></a>

## 隣接絶対差が2以上4以下の置換構成

長さ N の置換で各隣接2値の絶対差が2以上4以下になる配置を求める。

`permutation_with_neighbor_gaps_two_to_four(n)`：具体例、または nullopt。N=1は空の隣接条件を満たす。

1始まりでN≥5の場合、偶数を降順に並べた後、奇数を 5,1,3,7,9,… の順に連結する。橋渡しも含めた隣接差が2,3,4のいずれかになる。N=4 は2,4,1,3、N=2,3 はどの値も接続できない頂点があるため不可。時間・空間 $O(N)$。[CF1352 G](https://codeforces.com/problemset/problem/1352/G)。

<a id="all-splits-into-two-standard-permutations"></a>

## 2つの標準置換の連結に分割できる全境界

整数列 A を2個の非空連続区間へ分割する。それぞれが長さに対応する0,…,長さ−1の置換になる全分割位置を求める。

`split_into_two_standard_permutations(a)`：昇順の分割境界列。

相異なり非負の長さk列は最大値がk−1なら標準置換。前からと後ろからそれぞれ重複検査・最大値を更新して各長さの可否を求め、左右条件が同時に成立する境界を列挙する。一度重複や範囲外を検出した側は、その後も置換にならない。時間・空間 $O(N)$。[CF1330 B](https://codeforces.com/problemset/problem/1330/B)。

<a id="recover-permutation-from-last-opposite-threshold-pointers"></a>

## 未知閾値で値を二群に分けた直前出現の記録から順列と閾値を復元

1,…,N の置換と未知閾値Kに対し各値xより前に出現した値のうちx≤Kと反対側の最後の値を記録する。無ければ低側不足は0、高側不足はN+1。この記録から置換とKを求める。

`permutation_from_last_opposite_pointers(parent)`：1始まり置換と閾値、または nullopt。

各記録x→yはKがxとyの間であることを強制するので、全制約の共通範囲を取る。同じ親にぶら下がる値は同じ側の連続群をなし、その中で次の反対側の親になれる値は高々1個。番兵の群から始めて子群を列挙し、その次の親だけを群末尾に置く。全ラベル訪問と記録の再計算で正しさを確認する。時間・空間 $O(N)$。[CF1738 D](https://codeforces.com/problemset/problem/1738/D)。

<a id="construct-permutation-with-prescribed-inverted-subarray-count"></a>

## 逆転を含む区間の個数を指定する置換構成

長さ N の置換において転倒対を1個以上含む連続区間の総個数がちょうど K となるような置換を求める。

`permutation_with_inverted_subarray_count(n,k,limit=100)`：具体例または nullopt。既定N≤100、上限300。

厳密増加runの長さがlなら逆転を含まない長さ2以上区間が $l(l-1)/2$ 個。従って $N(N-1)/2-K$ を三角数の和で表し、使うrun長合計がN以下であることをDPで判定する。残りは長さ1とし、大小が逆の連続値ブロック内を昇順に配置すればそのrun列を実現する。時間 $O(N^3)$、空間 $O(N^2)$。[CF2145 D](https://codeforces.com/problemset/problem/2145/D)。

<a id="count-permutations-from-recursive-split-maxima"></a>

## 連続区間の分割履歴にある左右最大値から元置換数

未知の置換を最初1区間とし、現在の区間1個を非空の左右へ分割するたびに左右の最大値を記録する。その履歴を実現できる元置換の個数を求める。

`count_permutations_from_split_maxima_history(n,splits)`：個数 mod 998244353。左右最大値0始まり。

1分割で大きい方の最大値を持つ区間が選ばれ、小さい方が新しい最大値になる。よって最大値ラベルの最終順序はリストへの左右挿入で一意に定まる。未登場値は隣接する最大値アンカーの間なら大きい方未満、端の隙間なら端最大値未満で挿入可能（区間境界は大きい側に寄せられる）。未登場値を降順に挿入し、有効隙間数+既挿入項数を掛ければ同じ元置換を多重計数しない。時間 $O(N+Q)$、空間 $O(N)$。[CF1976 E](https://codeforces.com/problemset/problem/1976/E)。

<a id="count-colored-gravity-sort-preimages"></a>

## 色付き高さ順列の重力整列を同じ積層にする元列数

高さが1,…,Nの置換であるN行に、各行指定色の石を高さ個数だけ左詰めに置く。下方向へ重力で落とした各列の色順序が同じになる高さ置換と行色列の組数を求める。

`count_colored_gravity_preimages(p,color)`：個数 mod 998244353。APIで高さは0始まり、石個数は高さ+1。

高さhの列は高さ≥hの行の色を元順に並べたもの。hを降順に処理すると直前の色列へ1個の色を挿入する。その色自体は列間頻度差から一意で、同一結果になる挿入位置は挿入後の同色連続runの長さだけある。元行位置に対する非空連の先頭・末尾長を区間木で保持し、両側の同色run長を取得して積を取る。時間 $O(N\log N)$、空間 $O(N)$。[CF2064 E](https://codeforces.com/problemset/problem/2064/E)。
