---
title: 二進語の操作予算・短語の組み立て・頻度の修復
documentation_of: ../../daily/string/BinaryWordBudgetsAndAssemblies.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-construct-minimum-adjacent-bigram-collision-word"></a>

## 同じ連続2字を持つ位置対の数が最小となる語を作る

長さ $N$ と字種数 $K$ に対し、連続する2字がともに一致する開始位置の対が最も少ない語を構成する。

- **API:** `minimize_equal_adjacent_bigram_collisions(n,alphabet)`。使用字はaから順に1〜26種。
- **根拠:** 各2文字の出現数を $c$ とすると寄与は $c(c-1)/2$。全出現数は一定なので、各個数の差を高々1にできれば最適。完全有向グラフの全 $K^2$ 辺（ループ込み）を1度ずつ通るEuler閉路を反復し、その接頭辞を取れば達成する。
- **計算量:** $O(K^2+N)$ 時間、出力以外 $O(K^2)$ 空間。

<a id="text-binary-hole-fill-weighted-ordered-pair-cost"></a>

## 01と10の部分列の異なる料金を最小化して空欄を埋める

0・1・?の列と01・10の各料金に対し、?を二進文字に置換し、異なる文字の順序付き位置対の総料金を最小化する。

- **API:** `fill_binary_holes_minimizing_pair_penalties(s,c01,c10)`。料金は非負。全位置対数×高い方の料金がint64に収まる場合を扱う。
- **根拠:** 01が安いとき、?に代入した1とその右の?の0を入れ替えると費用は上がらない。二点間の各字による差もこの方向で同符号だからである。従って?に限って先に0、後に1という全境界だけ試せばよく、移す1字の寄与を左右の0・1数から更新する。10が安ければ文字を逆に扱う。
- **計算量:** $O(N)$ 時間、答えの語以外 $O(1)$ 空間。

<a id="text-palindrome-from-subsequence-of-short-word-pieces"></a>

## 短語列から順序を保って連結し非空回文を作る

長さ1〜3の英小文字列が順に並ぶ。一部の語を選んでその順に全文連結したとき、回文になる非空の選び方を求める。

- **API:** `palindrome_from_ordered_short_pieces(words)`。同一位置は1回、順序の並べ替えは不可。
- **根拠:** 単語自身が回文なら終わり。そうでなければ長さは2か3。回文となる列の先頭語と末尾語は短い方の長さだけ鏡で一致し、長さの差は高々1なのでこの2語だけでも回文になる。既出短語の辞書を引き、反転や1字長い候補を試す。
- **計算量:** 語数 $M$ として $O(26M\\log(M+2))$ 時間、$O(M)$ 空間。

<a id="text-adjacent-swaps-minimize-sum-of-neighbor-numerals"></a>

## 隣接交換の予算内で隣接2桁の十進値の和を最小化する

二進語から、隣り合う2桁をそれぞれ十進数として読んだ総和を考える。指定回数以下の隣接交換後の最小値を求める。

- **API:** `minimize_adjacent_binary_decimal_sum(s,budget)`。長さ0・1の和は0。総和はuint64で確認する。
- **根拠:** 長さ2以上なら各1は基本11を寄与するが、先頭なら1、末尾なら10を引ける。末尾の改善10は先頭の改善1を上回るので、まず末尾へ最小交換で1を置く。残った別の1が先頭まで届くならそれも移す。
- **計算量:** $O(N)$ 時間、達成語以外 $O(1)$ 空間。

<a id="text-flip-all-but-one-fixed-rounds-lex-maximum"></a>

## 毎回1位置だけ除く全反転をちょうど指定回数行って辞書最大にする

二進語と回数 $K$ に対し、毎回1位置を選んでその位置以外を全て反転し、ちょうど $K$ 回後の辞書順最大語を求める。

- **API:** `lex_greatest_after_all_but_one_bit_flips(s,rounds)`。位置を複数回選んでよい。空語では0回のみ。回数列を展開せず返す。
- **根拠:** 各ビットは $K$ の偶奇と自身の除外回数の偶奇で決まる。先頭から最後の一つ前までは、全反転だけでは0になる位置を1回だけ除けるなら除くのが辞書順最適。全ての余りを末尾に入れれば先頭側を変えずに回数が一致する。
- **計算量:** $O(N)$ 時間、$O(N)$ 出力空間。

<a id="text-replace-to-equal-positive-frequency-in-fixed-length-word"></a>

## 同じ長さを保つ点置換だけで全文の正頻度を平坦にする

英小文字列の好きな位置を別の文字に置き換え、現れる全ての文字の出現回数を等しくする最小置換数と語を求める。

- **API:** `replace_to_equal_positive_letter_counts(s)`。削除・追加はせず、置換後の使用字集合は自由。
- **根拠:** 最終字種数 $d$ は $N$ の約数で各目標個数は $N/d$。各文字で元のまま残せる個数は元頻度と目標個数の小さい方なので、頻度上位 $d$ 種で最大化できる。最も多く残る $d$ を使い、残余位置を不足字へ置換する。
- **計算量:** $O(N+26^2)$ 時間、$O(N+26)$ 空間。

<a id="text-count-paired-words-with-one-absent-and-all-others-odd"></a>

## 連結すると1種だけ欠けて残り全種が奇数個になる語の組を数える

固定アルファベット上の語列に対し、異なる2位置を選び、連結内にちょうど1種だけ現れず他の各文字が奇数回ずつ現れる組を数える。

- **API:** `count_word_pairs_missing_one_with_odd_counts(words,alphabet=26)`。aから順に2〜26種を使用。各ペアの順序は区別しない。
- **根拠:** 欠ける文字を固定し、その文字が元から一度もない語だけを走査する。必要な奇数集合と現在の奇数集合の対称差が相手の奇数集合なので、そのマスクの以前の個数を足す。欠ける文字は一意で重複計数しない。
- **計算量:** 総文字長 $L$・語数 $M$・字種数 $K$ で $O(L+KM\\log(M+2))$ 時間、$O(M)$ 空間。

<a id="text-count-substrings-frequency-bounded-by-distinct-kinds"></a>

## 各文字頻度が区間自身の字種数以下の連続区間を数える

文字列に対し、その区間内で最も多い文字の個数が、その区間に存在する異なる文字の数以下である非空連続区間を数える。

- **API:** `count_factors_with_no_frequency_above_diversity(s)`。任意バイト。元問題は十進数字。答えはuint64。
- **根拠:** ある区間の字種数が $d$ なら、条件下で長さは高々 $d^2$。全文字種数を $K$ として各左端から高々 $K^2$ だけ延ばし、最大頻度と異字数を1字ずつ更新して判定する。
- **計算量:** $O(N(256+K^2))$ 時間、$O(256)$ 空間。

<a id="text-all-distinct-bit-flip-sizes-that-can-palindromize"></a>

## 相異なる何位置を一度ずつ反転すれば回文を作れるか全て求める

二進列に対し、相異なるちょうど $k$ 個の位置を1回ずつ反転した語が回文になり得るかを、全ての $k$ について求める。

- **API:** `bit_flip_cardinalities_for_palindrome(s)`。同じ位置を2回反転して操作数を消費することは不可。
- **根拠:** 鏡像の不一致対は片側だけ、一致対は両側かどちらも反転しなければよい。中心があれば独立に1反転できる。不一致対数を $B$ とすると $B$ から $N-B$ まで、長さ偶数なら $B$ と同じ偶奇だけ選べる。
- **計算量:** $O(N)$ 時間、$O(N)$ 出力空間。

<a id="text-next-decimal-palindrome-with-digit-equal-to-frequency"></a>

## 各使用桁がその数字と同じ回数現れる次の十進回文を求める

非負整数の十進表記に対し、現れる各桁 $d$ がちょうど $d$ 回使われる回文のうち、入力を厳密に超える最小の数を求める。

- **API:** `next_palindromic_decimal_with_self_counted_digits(bound)`。先行0は数として無視する。上限値の精度に依存しない。0の桁は使用できない。
- **根拠:** 1〜9の使用有無を決めれば在庫が一意に決まる。奇数枚の桁が2種以上なら回文は不可能。同長では既存の比較語を超える最小回文並べ替えを再利用し、長ければ左半分を昇順に並べた最小候補を使う。全候補を数値順に比較する。
- **計算量:** $O(N+2^9\\cdot256\\cdot45)$ 時間、入力以外は固定上限の補助空間。

## 使用例

~~~cpp
#include "daily/string/BinaryWordBudgetsAndAssemblies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(minimize_equal_adjacent_bigram_collisions(4,1)=="aaaa");
    assert(fill_binary_holes_minimizing_pair_penalties("0?1",2,3).first==4);
    assert(palindrome_from_ordered_short_pieces({"ab","cd","cba"}));
    assert(minimize_adjacent_binary_decimal_sum("1010",0).sum==21);
    assert(lex_greatest_after_all_but_one_bit_flips("100001",3).word=="111110");
    assert(replace_to_equal_positive_letter_counts("hello").first==1);
    assert(count_word_pairs_missing_one_with_odd_counts({"a","b"},3)==1);
    assert(count_factors_with_no_frequency_above_diversity("77")==2);
    assert(bit_flip_cardinalities_for_palindrome("101")[2]);
    assert(next_palindromic_decimal_with_self_counted_digits("2")=="22");
}
~~~
