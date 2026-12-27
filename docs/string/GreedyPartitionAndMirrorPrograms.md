---
title: 1字編集後の貪欲分割・隣接消去・二語回文
documentation_of: ../../daily/string/GreedyPartitionAndMirrorPrograms.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-maximize-greedy-pieces-by-one-symbol-change"></a>

## 1文字置換後の異字数制限つき貪欲分割数を最大化する

各片が高々 $k$ 字種となるよう、左から可能な限り長く切る規則がある。元語の高々1文字を置換して、この規則の作る片数を最大化する。

- **API:** `maximize_greedy_alphabet_pieces_after_one_edit(s,k)`。英小文字、$1\le k\le26$。元位置は削除しない。
- **根拠:** 編集直前までの確定片数と使用字集合を前計算。編集後の次の切れ目は、まだ片にない文字のうち許容数を超える字が初めて現れる位置。各字の次出現を近い順に持ち、そこから後は元の接尾辞分割数を使う。
- **計算量:** $O(26^2N)$ 時間、$O(N+26)$ 空間。

<a id="text-count-binary-minority-budget-windows-in-range"></a>

## 少ない方の個数が予算内にある二進部分区間を区間照会する

二進語と $k$ に対し、各指定区間の内側で0と1の少なくとも一方が $k$ 個以下である非空部分区間の個数を求める。

- **API:** `BinaryMinorityWindowCountIndex(s,k); count(l,r)`。半開区間。全部分区間数がuint64に収まる長さまでを対象にする。
- **根拠:** 右端ごとの最小の有効左端は単調。照会左端がまだ有効な範囲では三角数、その左端が初めて無効となる右端以後は本文全体での右端別有効数の累積差となる。両境界を尺取りで前計算する。
- **計算量:** 構築 $O(N)$ 時間・空間、1照会 $O(1)$ 時間。

<a id="text-least-word-at-cyclic-letter-distance-budget"></a>

## 各位置を独立な循環英字シフトで動かして予算内の最小語にする

英小文字列と予算に対し、任意の位置をアルファベット円環上で1つ前か後ろへ移す操作で得られる辞書順最小語を求める。

- **API:** `least_word_with_local_cyclic_budget(s,budget)`。各位置の移動は他の同じ字に影響しない。
- **根拠:** 先頭からその位置を最小にすることが優先。aまでの最短循環距離を払えるならaにする。届かない場合は折り返しもaに達しないので、残額だけ通常順で下げるのが最小。
- **計算量:** $O(N)$ 時間、結果以外 $O(1)$ 空間。

<a id="text-directional-cyclic-letter-walk-conversion"></a>

## 方向別・出発字別料金で二語を一致させる最少費用を求める

等長の英小文字列と各出発文字から前後へ1字動く料金に対し、一方を他方に一致させる費用を求める。

- **API:** `minimum_directional_letter_walk_cost(s,t,forward,back)`。料金は非負uint64。利用されない方向の経路の溢れは無害に扱い、結果の超過のみ例外。
- **根拠:** 非負のサイクルは除去できるので、円周上の二文字間の最適経路は全て前向きか全て後ろ向き。26組の開始字から両方向の距離表を作って各位置で加える。
- **計算量:** $O(26^2+N)$ 時間、$O(26^2)$ 空間。

<a id="text-two-fixed-uniform-appends-length-range-count"></a>

## 長さが異なる黒白の固定塊を追記して作れる語数を集計する

空語から0をまとめて $z$ 字、または1をまとめて $o$ 字追加できるとき、完成長が指定範囲内となる異なる二進語の個数を求める。

- **API:** `count_two_uniform_append_words(low,high,zeros,ones,mod)`。ブロック長と法は正。長さ0は空語1個。
- **根拠:** 最終文字で最後に足した塊の種類が一意に決まり、その塊を取り除けば短い完成語になる。従って出力語とブロック列は一対一。長さ別DPで二種類の直前長から加える。
- **計算量:** 最大長 $H$ に対し $O(H)$ 時間・空間。

<a id="text-iterate-fixed-width-decimal-block-sums"></a>

## 十進語を固定幅に切って各桁和を連結する縮約を反復する

十進語と幅 $k$ に対し、長さが $k$ を超える間は左から $k$ 字ずつ切って各片の桁和の十進表記を連結し、最後の語を求める。

- **API:** `reduce_decimal_digit_sum_blocks(s,k)`。$k\ge2$。末尾片だけ短くてよい。各片の桁和はuint64で確認。
- **根拠:** 各片の出力桁数は元の桁数以下。長さが変わらない回は2桁以上の完全な片で繰上りが起き、全文の桁和が厳密に減る。長さと桁和の和が下がるので反復は終了する。
- **計算量:** 実際の各回の長さ合計を $T$ として $O(T+N)$ 時間、$O(N)$ 空間。

<a id="text-erase-adjacent-cyclic-neighbors-for-least-word"></a>

## アルファベットで隣の隣接文字対を消して最小の語にする

英小文字列から、文字列上で隣接しかつ英字円環上でも隣接する2字を繰り返し消す。任意の時点で止められるときの辞書順最小語を求める。

- **API:** `least_word_after_neighbor_letter_pair_removals(s)`。aとzも隣。左端優先の消去規則ではない。
- **根拠:** 区間の先頭を消す相手とは、その間の全体が空になって初めて隣接する。消去可能区間表を右から作り、接尾辞ごとに先頭を残す候補と、空にできる内側をまたいで対を消す全候補の辞書順最小を取る。
- **計算量:** $O(N^3)$ 時間、$O(N^2)$ 空間。

<a id="text-longest-palindrome-from-two-contiguous-word-factors"></a>

## 二語から連続片を一つずつ取って連結した最長回文の長さを求める

語 $S,T$ からそれぞれ空でもよい連続片を選び、この順で連結した回文の最大長を求める。

- **API:** `longest_palindrome_by_two_contiguous_factors(s,t)`。部分列でなく各語の連続区間だけを使用。
- **根拠:** Tを逆転して、両片の外端から等しい字を対にして削る。どちらかが先に終わった後の中心はもう片側でその位置から始まる回文であり、各位置の最長をManacherから得る。2語の照合位置対を逆順に処理して、1対追加か中心へ移行かの大きい方を取る。
- **計算量:** $O(NM+N+M)$ 時間、$O(N+M)$ 空間。

<a id="text-least-literal-placement-exact-truth-mask"></a>

## 全開始位置の一致・不一致指定を厳密に満たす最小語を求める

固定パターンと各開始位置の真偽列に対し、真の位置だけでちょうどパターンが現れる辞書順最小の英小文字列を作る。

- **API:** `least_word_for_exact_literal_window_mask(mask,pattern)`。長さ $M>0$ のパターンに対し出力長は $L=|mask|+M-1$。T/Fのみ。
- **根拠:** KMP状態を使うと次字でパターンが終わるかを判定できる。その真偽が指定に合う遷移だけで残りを埋め切れるかを逆向きDPにし、前から達成可能な最小字を順に選ぶ。
- **計算量:** $O(26LM+26M)$ 時間、$O(LM+26M)$ 空間。

<a id="text-equalize-letters-with-adjacent-promotion"></a>

## 追加・削除・1段昇格で全ての正の文字頻度をそろえる

英小文字列に対し、1字追加・1字削除・1字を直後の英字に変更する操作で、現れる全ての文字の頻度を等しくする最少回数を求める。

- **API:** `equalize_frequencies_by_deleting_adding_or_promoting(s)`。zをaに戻す操作は不可。空語も均一とみなす。
- **根拠:** 目標頻度 $h$ と採用する字を決めれば、追加削除だけの費用は頻度差の絶対値和。余剰を直後の不足へ渡す1段昇格だけが、削除＋追加に比べ1回得で、2段以上は得にならない。各隣接対の節約は両字の採否だけで決まるので2状態のDPで最適化する。最大元頻度より大きな目標は下げても不利にならない。
- **計算量:** 最大頻度 $F$ に対し $O(N+26F)$ 時間、$O(26)$ 空間。

## 使用例

~~~cpp
#include "daily/string/GreedyPartitionAndMirrorPrograms.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(maximize_greedy_alphabet_pieces_after_one_edit("accca",2).pieces==3);
    assert(BinaryMinorityWindowCountIndex("0011",0).count(0,4)==6);
    assert(least_word_with_local_cyclic_budget("zbbz",3).word=="aaaz");
    std::array<std::uint64_t,26> cost{};cost.fill(1);
    assert(minimum_directional_letter_walk_cost("az","za",cost,cost)==2);
    assert(count_two_uniform_append_words(3,3,1,1)==8);
    assert(reduce_decimal_digit_sum_blocks("11111222223",3)=="135");
    assert(least_word_after_neighbor_letter_pair_removals("abc")=="a");
    assert(longest_palindrome_by_two_contiguous_factors("abcde","ecdba")==5);
    assert(least_word_for_exact_literal_window_mask("F","d")=="a");
    assert(equalize_frequencies_by_deleting_adding_or_promoting("aaabc").cost==2);
}
~~~
