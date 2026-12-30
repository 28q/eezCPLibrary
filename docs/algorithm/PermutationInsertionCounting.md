---
title: 挿入操作・部分転倒表・置換統計の数え上げ
documentation_of: ../../daily/algorithm/PermutationInsertionCounting.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationInsertionCounting.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(inversion_count_insertion_profile(7)[7]==682);
    assert(count_diagonal_prefix_square_overlaps({1,2,3})==1);
    assert(count_ordered_one_position_swap_matchings("1010","1100")==3);
    assert(sum_squared_inversions_over_partial_completions({2,-1,1,-1})==29);
}
~~~

<a id="count-sequences-by-inserting-current-inversion-count"></a>

## 現在転倒数を挿入して得る列の個数

初期列[0,1]から、その時点の全転倒数と同じ整数を任意位置へ1個挿入する。長さNまでの各長さの相異結果列数を求める。

`inversion_count_insertion_profile(n,mod)`：長さ別の相異列数 mod（合成数も可）。N≤10^7。

転倒数kは非減少。k=0の列は1個、k=1の列は $0^a10 1^b$（a≥1）で長さmならm−2個。k≥2では最大値より転倒数が大きいB状態と、最大値が転倒数に等しく同値が末尾ランにあるE状態に分け、Eの末尾ラン長の総和をTとする。Bから転倒が増える挿入はm通り、Eからは重複末尾を除いたm−ラン長通り。k=1から増える候補の総数は $(m-2)(m+1)/2$。末尾へ挿入するとEになり、Eのランは1伸び、BからEならラン長1。厳密増加で新最大値を末尾以外に入れた結果では、その新最大値の非末尾出現を消すと前状態が一意に復元される（k=1は既存逆転1を残す前状態で一意）。よって状態数とTの3変数漸化式。時間・出力込み空間 $O(N)$。[CF2039 E](https://codeforces.com/problemset/problem/2039/E)。

<a id="count-bubble-sweep-preimages-from-partial-inversion-code"></a>

## バブル掃引後の部分転倒表から元置換数

未知初期置換を左から右への全隣接逆転交換でK回掃引する。結果の位置iより前に大きい値がある個数を一部指定（−1未指定）し、元置換の個数を求める。

`count_bubble_preimages_from_partial_inversion_code(code,k,mod)`：個数 mod。K≥0。

先行大値を1つ以上持つ値は各掃引で1つ左へ移動し、先行大値数が1減る（そうでない値は右へ移動し得る）。K回後の位置iの非零コードは元位置i+KのコードからK引いたもの。元コードの各桁は独立に0,…,jを選べ、指定0なら元コード≤K、正なら元コードを一意に指定する。末尾K桁は必ず0。各桁の選択数を掛ける。時間 $O(N)$、追加空間 $O(1)$。[CF1677 D](https://codeforces.com/problemset/problem/1677/D)。

<a id="count-permutations-by-diagonal-prefix-square-overlap"></a>

## 置換行列の各先頭正方形内の1数指定で置換数

各i=1,…,Nについて、先頭i項のうち値がi未満（値0始まり）の個数 A[i−1] が完全に指定される。満たす置換を数える。

`count_diagonal_prefix_square_overlaps(overlap,mod)`：個数 mod。

先頭i−1行列に片側だけ接続済みの行と列はそれぞれ $u=i-1-A_{i-1}$ 個。次の行列を追加したとき正方形内の新しい1数dは0,1,2のどれか。d=0なら両方を未確定にして1通り、d=1なら同士を結ぶ1通りか既存片側と結ぶ2u通り、d=2ならそれぞれ既存片側と結ぶ $u^2$ 通り。最後の未確定がない条件と全遷移積を計算する。時間 $O(N)$、空間 $O(1)$。[CF1909 F1](https://codeforces.com/problemset/problem/1909/F1)。

<a id="count-simple-interval-free-permutations"></a>

## 非自明な連続値域区間をもたない置換数

長さn=1,…,Nの置換で、長さ2以上n未満の区間の値集合が連続整数になるものを1つも含まない置換を数える。

`simple_interval_free_permutation_counts(n,mod)`：各nの個数 mod（合成数可）。N≤600。

置換の代入分解定理により、長さ≥2の置換は直和分解可能、斜和分解可能、または長さ≥4の単純置換の膨張のいずれかに一意に分類される。全数n!から直和分解可能な数（直和既約の漸化式で計算）の2倍を除き、既知の短い単純置換の膨張数を引く。膨張数は正サイズの任意置換を各スロットに配置した母関数の係数。係数をDPで全て計算する。時間 $O(N^3)$、空間 $O(N^2)$。[CF1089 I](https://codeforces.com/problemset/problem/1089/I)。

<a id="count-rearrangements-with-bounded-adjacent-drop"></a>

## 隣接下降差D以下の相異再配置数

整数多重列 A と非負整数Dに対し、再配置Bの全隣接対が $B_{i+1}\ge B_i-D$ を満たす相異列数を求める。

`count_bounded_adjacent_drop_rearrangements(a,d)`：個数 mod 998244353。N≤3,000,000。

一旦すべての出現を区別して数える。大きい値から挿入し、現在最小のxを入れる位置は先頭または前値がx+D以下の箇所。xを削除してもその前後の差条件は壊れないため、これらは必要十分な挿入位置。ソート済み列で閾値の右端が単調なことを利用し、全選択数の積から各同値頻度の階乗を割る。時間 $O(N\log N)$、空間 $O(N)$。[ABC431 F](https://atcoder.jp/contests/abc431/tasks/abc431_f)。

<a id="sum-squared-inversions-over-partial-permutation-completions"></a>

## 部分置換全補完で転倒数二乗和

一部の位置に置換値が指定された列 A（−1 未指定）から全置換を補完する。各補完の転倒数の二乗を合計する。

`sum_squared_inversions_over_partial_completions(a)`：総和 mod 998244353。N≤5000。

固定同士の転倒数F、未指定同士の転倒数J、混合転倒数Hに分ける。M個の未指定値の一様順列に対し $E[J]=M(M-1)/4$、分散 $M(M-1)(2M+5)/72$。未指定位置iへ値vを割り当てた混合寄与h(i,v)の全和・二乗和・行列別和で $E[H^2]$ を計算し、同じ行・列の同時割当がない項を包除する。i,vを固定したときのJの条件付き期待値も、残るM−1値内の転倒とiに関わる転倒で閉形式になるので $E[JH]$ を総和できる。全てを合成してM!を掛ける。時間 $O(N^2)$、空間 $O(N)$。[ABC330 G](https://atcoder.jp/contests/abc330/tasks/abc330_g)。

<a id="count-ordered-one-position-swap-matchings-for-binary-target"></a>

## 二値列の1の出現位置で順に交換して列を一致させる順序対数

二値語A,Bの1位置の個数Kが等しい。各々の1位置列を独立に任意順へ並べ、同じ順位の2位置をAで順次交換する。AがBになる順序対の個数を求める。

`count_ordered_one_position_swap_matchings(a,b)`：個数 mod 998244353。長さ≤20000。1個数不一致なら0。

1位置間の全単射は、Aのみの1からBのみの1へ繋がるd本の有向道と、共通1位置c個の一部で出来る有向巡回に分解される。各道の交換は終点から逆順に行う必要十分条件があり、長さrなら全順序の寄与は1/r!。道中の共通位置の選択と余りの巡回置換を数えると、共通位置の配分ごとに c!d! 通り。生成関数 $((e^x-1)/x)^d$ の0,…,c次係数和が順序制約の重みとなる。第2種Stirling数 $S(s,d)$ により最終答えは $K!c!(d!)^2\sum_{s=d}^{K} S(s,d)/s!$。時間 $O(N+Kd)$、空間 $O(K)$。[AGC019 E](https://atcoder.jp/contests/agc019/tasks/agc019_e)。
