---
title: 語の連結順位・接頭辞被覆・括弧の対応
documentation_of: ../../daily/string/WordCollectionsAndParenthesisPlans.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-second-permuted-block-concatenation"></a>

## 全語を一度ずつつないだ表記の2番目を求める

語の列に対し、全添字順列による連結結果を辞書順に重複込みで並べたときの2番目を求める。

- **API:** `second_word_block_permutation(words)`。空語・同じ語の別添字にも対応。同点なら1番目と同じ語を返す。
- **根拠:** 隣接語を $xy<yx$ で整列して最小を作る。同順がないなら、最小以外の順列は整列交換していく途中で最小列の隣接交換に到達する。離れた2箇所の候補なら、より前を変えた方が大きい。従って最後の2箇所だけを比較する。
- **計算量:** 語数 $M$、最長語長 $L$、総長 $T$ として $O(T+LM\log M)$ 時間、$O(M+T)$ 空間。

<a id="text-rank-concatenations-of-reusable-blocks"></a>

## 辞書から重複可で決めた個数をつなぐ語の順位を指定する

辞書と選択回数、正の順位に対し、復元抽出で選んだ語をつないでできる全表記の中から辞書順で指定順位のものを求める。

- **API:** `ranked_fixed_count_word_concatenation(words,k,rank,cell_cap)`。順位は1始まり。辞書の語は非空。全数より大きい場合は空のoptional。状態表の明示上限あり。
- **根拠:** 辞書語のどの文字まで到達し、何語を終えたかに従って現在の接頭辞の解析数を保つ。次字ごとに残りの全選択方法数を掛け、完成した語を先に、その後に次字の小さい順に数えて順位を下げる。数は元の順位で飽和させる。
- **計算量:** 選択回数 $K$、辞書総長 $T$、出力長 $L$ に対し $O((L+1)(KT+256))$ 時間、$O(KT+L)$ 空間。

<a id="text-maximum-distance-noncrossing-bracket-pairs"></a>

## 対応する括弧位置の値の絶対差総和を最大化する

偶数長の整数列に対し、対応括弧の各位置対で値の差の絶対値を合計したときに最大になる正しい括弧列を求める。

- **API:** `maximize_matched_value_difference(values)`。符号付き64ビット入力。合計得点がuint64を超えれば overflow_error。
- **根拠:** 値の上位半分の和から下位半分の和を引いた値が上界。各位置を上下の2色に分け、スタック先端と異色なら閉じると、常にスタックに1色だけが残る。両色同数なので最終的に空になり、全対が上下をつないで上界に達する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-permute-fixed-bag-to-avoid-palindrome-window"></a>

## 所与の文字在庫を使い切り指定幅の回文を避ける語を数える

語と正の窓幅に対し、文字を全て並べ替えた異なる語のうち、その幅の回文を含まない語の数を求める。

- **API:** `count_palindrome_window_free_permutations(s,k,max_nodes)`。小規模入力向け（長さ63まで、既定探索上限2000万節）。打切りで部分答えを返さず length_error。$k=2$ は「同じ文字を隣接させない並べ替え」（CSES 2421の条件）となるが、その大規模入力向けの高速計数はこのAPIの対象外。
- **根拠:** 同じ字の候補は元添字順だけ許して同じ語を一度にする。新しい字で初めて生じうる禁止窓は末尾の1個だけなので、その回文性を調べて枝を打ち切る。
- **計算量:** 訪問した接頭辞数 $V$ と試した延長数 $E$ に対し $O(NV+KE+N\log N)$ 時間、$O(N)$ 空間。

<a id="text-count-two-equal-halves-successive-digits"></a>

## 同じ桁の前半と1大きい桁の等長な後半の出現を数える

十進語に対し、前半が同じ桁、後半がその1大きい桁である正の偶数長の語について、区間としての出現数と部分列としての埋込み数を求める。

- **API:** `equal_halves_with_successor_digit(s,prime)`。区間数は正確、部分列数は素数法。入力長が法未満である必要がある。
- **根拠:** 区間数は隣り合う適切なrun長の最小値。部分列は前半の最後に採る桁位置を固定する。同じ桁が左に $a$ 個、次の桁が右に $b$ 個なら、選び方は Vandermonde の畳み込みで $\binom{a+b}{a+1}$。
- **計算量:** 素数法 $p$ の入力検査込み $O(N+\sqrt p)$ 時間、$O(N)$ 空間。

<a id="text-fixed-order-digit-writes-maximum"></a>

## 指定順の桁上書きを全て使って最大表記を作る

十進語と書き込む桁の列に対し、各桁を与えられた順に元語の好きな1位置に必ず上書きして得られる最大の表記を求める。

- **API:** `greatest_after_mandatory_decimal_writes(s,digits)`。指示が空ならそのまま。位置の再利用可。
- **根拠:** まず採用しない書込みを無視し、未使用最大桁で左から改善できる位置だけ変える。最後の指示の桁は結果に一つ必須。なければ最後の位置で引き受け、あればその位置で引き受ける。その位置を最終書込み以前の不要指示の書き捨て先にもできる。
- **計算量:** $O(N+M)$ 時間、結果込み $O(N)$ 空間。

<a id="text-binary-prefix-cover-subset-updates"></a>

## 登録語の部分集合が全ての二進路を覆う選び方を数える

二文字アルファベットの語を逐次登録したとき、全ての無限語が少なくとも一つの選択済み語を接頭辞にもつような登録項目の部分集合数を求める。

- **API:** `BinaryPrefixCoverSubsetCounter(mod,a,b); add(s); count()`。同じ語の別登録を区別する。空語の登録可。既定アルファベット A・B。
- **根拠:** 各節で、その節の語を1個以上採る選び方は部分木内の全選び方から全ての節末端語を除く選び方を引いた数。節の語を採らないなら、両子で同時に被覆が必要。登録経路だけを下から更新する。
- **計算量:** 長さ $L$ の追加で $O(L+1)$ 時間、全節数 $V$ に対し $O(V)$ 空間。

<a id="text-minimum-swaps-or-flips-to-dyck"></a>

## 任意交換と単字反転に別料金を付けて括弧を修復する

括弧列と交換・反転の単価に対し、任意の二位置交換または開閉反転で正しい列にする最小費用を求める。

- **API:** `cheapest_dyck_by_swaps_or_flips(s,swap_cost,flip_cost)`。返す交換列の後に反転列を適用する。奇数長は不可能。費用超過は overflow_error。
- **根拠:** 対応を打ち消すと、閉じだけ $C$ 個の後に開きだけ $A$ 個が残る。接頭辞と接尾辞の高さ不足から、閉じ→開きを $\lceil C/2\rceil$ 箇所、逆向きを $\lceil A/2\rceil$ 箇所以上変える必要がある。最初の閉じと最後の開きからそれだけ変えれば達成。反対向きの変更2個は安ければ1交換で代用する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-median-word-under-adjacent-binary-swaps"></a>

## 二値語群への隣接交換距離の総和を最小にする代表語を選ぶ

同じ長さ・同じ1の個数をもつ二値語の列に対し、全語への隣接交換回数の総和が最小になる代表語を求める。

- **API:** `median_for_adjacent_binary_swaps(words)`。語数は3に限らない。偶数なら各1位置の下側中央値を採る。uint64の合計を超えれば overflow_error。
- **根拠:** 二語の距離は、各 $j$ 番目の1の位置の差の絶対値の和。語群の各 $j$ について中央値を選ぶと総和が最小で、各語の位置が狭義増加なので中央値列も狭義増加し1語として実現できる。
- **計算量:** 語数 $M$、1の個数 $H$、1語長 $N$ に対し $O(MN+HM\log M)$ 時間、$O(N+M(H+1))$ 空間。

<a id="text-query-balanced-subsequence-around-slash"></a>

## 区間内で斜線を挟む等長の1列と2列の最長部分列を求める

1・2・斜線の語と区間に対し、1を同数の2と斜線の左右で選んで作る部分列の最長長を求める。

- **API:** `SlashBalancedSubsequenceIndex(s); longest(l,r)`。斜線単体の長さは1。範囲違反は out_of_range。
- **根拠:** 選ぶ斜線を固定すると左右の1と2の小さい個数だけを採れる。斜線を右へ動かすと左個数は非減少、右個数は非増加。大小が逆転する境界の直前直後で最適値が得られる。
- **計算量:** 構築 $O(N)$ 時間・空間、1照会 $O(\log N)$ 時間。

## 使用例

~~~cpp
#include "daily/string/WordCollectionsAndParenthesisPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(second_word_block_permutation({"a","b","c"})=="acb");
    assert(ranked_fixed_count_word_concatenation({"b","a"},2,3)=="ba");
    assert(maximize_matched_value_difference({3,1,2,4}).score==4);
    assert(count_palindrome_window_free_permutations("aab",2)==1);
    assert(equal_halves_with_successor_digit("1122").subsequences_mod==5);
    assert(greatest_after_mandatory_decimal_writes("191","325")=="593");
    BinaryPrefixCoverSubsetCounter counter; counter.add("A"); assert(counter.add("B")==1);
    assert(cheapest_dyck_by_swaps_or_flips(")(",2,3)->cost==2);
    assert(median_for_adjacent_binary_swaps({"01","10","01"})->total==1);
    assert(SlashBalancedSubsequenceIndex("111/22").longest(0,6)==5);
}
~~~
