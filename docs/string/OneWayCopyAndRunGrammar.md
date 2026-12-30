---
title: 左隣の同時コピー・二値列置換・文字列圧縮
documentation_of: ../../daily/string/OneWayCopyAndRunGrammar.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-parallel-left-neighbor-copy-journey"></a>

## 左隣の直前値の同時コピーによる二列一致の最小操作回数

等長の二文字列に対し、各操作で全位置が独立に自分か左隣の操作直前の文字を選ぶ。一方を他方に変換する最小操作回数と中間列を求める。

- **API:** `shortest_parallel_left_copy(s,t); emit_parallel_left_copy_rounds(s,t,limit,callback)`。回数制限を超える場合または到達不能ならコールバックを呼ばない。
- **根拠:** 文字の出所は非減少で、各文字が進めるのは1ラウンド1位置。右から近い一致字を選ぶと全ての起点が成分ごとに最も右になり、必要最大移動距離が最小になる。残り $d$ ラウンド時点の位置を、起点と $i-d$ の大きい方に定めると、異なる起点の経路はぶつからず下界を達成する。
- **計算量:** 回数と起点は $O(N)$ 時間・空間。全 $D$ ラウンドの出力は $O(ND)$ 時間、出力を蓄積しなければ $O(N)$ 空間。

<a id="text-minimum-all-nonpalindrome-factor-partition"></a>

## 全区間が非回文となる最小連続分割

語に対し、全ての片が非回文となる非空連続片への分割のうち最少片数と切れ目を求める。

- **API:** `minimum_nonpalindromic_partition(s)`。空語は0片。
- **根拠:** 全文が非回文なら1片。非定数の回文では最初の異字までを $A^kB$ とする。ここで切れないなら残りも回文ゆえ全文は周期 $k+1$、従って $(A^kB)^mA^k$ 型。$m=1$ ではBを各片に配れず、$k=1$ では奇数長の交互語を偶数長の非回文だけに分けられない。それ以外は最初の $k+2$ 字で切れば両片非回文。よってManacherで全切れ目を試せば十分。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-double-one-slide-factor-equivalence"></a>

## 011↔110 の置換による最小変換回数と区間到達判定

二進語に対し、011と110の相互置換による最少手数を求める。同じ本文の等長二区間については到達可否を繰り返し照会できる。

- **API:** `minimum_double_one_slides(s,t); DoubleOneSlideIndex(s); equivalent(a,b,len)`。手数はuint64。索引内部は既存SuffixIndexのintサイズ制限。
- **根拠:** 1手は1個の0を他の0を越えず2位置動かす。左から対応させた0の相対添字の偶奇が全て等しいことが必要。各0間の1の個数は偶奇を保ち、余分な1の対を隣の区間へ輸送すれば十分。区切りを通過する必要対数を足すと、対応する0の位置差の絶対値の和の半分。区間版は0位置の偶奇列と反転列を作りLCEで照合する。
- **計算量:** 距離 $O(N)$ 時間・$O(1)$ 空間。索引構築 $O(N\log N)$ 時間、各照会 $O(1)$ 時間。

<a id="text-replace-repeated-word-phrase-by-initials"></a>

## 同じ語句の非交差出現を一種の略語に換えた最短文を求める

空白区切りの語列に対し、一つの語句の互いに重ならない2箇所以上の出現を各語の頭文字だけの略語に置換した後の最短長を求める。

- **API:** `minimum_length_with_one_acronym(words)`。置換なしも選べる。各語は非空で空白を含まない。略語内には空白を入れない。
- **根拠:** 各語に同一性IDを付け、語列の接尾辞間LCP表を作る。候補の最初の出現・長さを固定すれば同じ長さの出現を左から採れるだけ採ると個数最大。同一語句では1回の節約長が一定なので全候補の最良を返す。
- **計算量:** 語数 $N$ で $O(N^3)$ 時間・$O(N^2)$ 空間。別に辞書で語文字列を比較するコストがかかる。

<a id="text-minimum-radix-value-from-joined-decimal-digits"></a>

## 各桁を区切りなしの十進数で書いた基数表記の最小値を求める

基数と十進数字列に対し、各基数桁を先頭0なしの十進数で書いて連結した結果が指定列となる最小の非負整数を求める。

- **API:** `minimum_value_of_joined_radix_digits(s,base)`。基数2以上、全体も桁内も先頭0禁止（単独の0は可）。最小値自身がuint64に収まらなければ例外。
- **根拠:** 各切れ目でその左を表す最小値を持ち、次の正規十進片の値が基数未満なら1桁進める。将来の同じ桁列を連結するとき、それ以前の値が小さいほど有利。桁の計算と基数累積の双方に溢れ判定を入れる。
- **計算量:** 基数の十進桁数 $D\le20$ に対し $O(ND)$ 時間・$O(N)$ 空間。

<a id="text-validate-word-plus-filtered-echo"></a>

## 元語と指定字を除いた元語の連結になっているか判定する

語と除外文字に対し、ある接頭辞と、そこから除外文字を全て消した語の連結として表せるか求める。

- **API:** `split_at_self_filtered_echo(word,omitted)`。既定の除外字はa。空のコピーも許す。
- **根拠:** 除外字以外は全体にちょうど2組現れる。従ってその個数の半分がコピーの長さを一意に決める。候補接頭辞で除外字を飛ばし、それ以外が後半と順に等しいことを確認する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-invert-repeated-left-median-drain"></a>

## 中央左の文字を順に消した記録を元の位置順へ戻す

毎回、残りの語の左寄り中央1字を記録して消した列に対し、元の文字順を求める。

- **API:** `undo_successive_left_median_erasure(trace)`。偶数長では二つの中央の左を選ぶ。
- **根拠:** 取り出す元位置は左中央から始まり、残長の偶奇に応じて、これまで使った位置の左端・右端のすぐ外に交互に来る。記録を先頭から読んでdequeの適切な端へ1字ずつ足す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-rotate-to-maximize-linear-run-count"></a>

## 全巡回シフト後の極大同字連続区間数最大化

語を自由に循環回転した後の、線形な同一文字ランの最大個数と、それを達成する全ての回転開始位置を求める。

- **API:** `rotations_with_most_equal_runs(s)`。空語では最大0、恒等回転の開始添字0のみ。
- **根拠:** 円周上の異字境界の個数は一定。ある辺を切って線形にすると、ラン数は1と、切れ目以外の異字境界の個数の和になる。全ての辺を1回ずつ評価する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-one-nested-erasure-to-remove-all-bracket-pairs"></a>

## 開き括弧 k 個の後に閉じ括弧 k 個を選ぶ部分列削除の最小操作回数

括弧列に対し、開き括弧を $k$ 個選んだ後に閉じ括弧を $k$ 個選んで同時に消す操作を、もう何も消せなくなるまで行う最少手順を求める。

- **API:** `erase_nested_subsequence_until_none(s)`。元語は正しい括弧列でなくてもよい。残りが空である必要もない。
- **根拠:** 最左の残った開きと最右の残った閉じがこの順なら対にし、内側へ進む。選んだ開きは全て選んだ閉じより左にあり、まとめて1手となる。残りには開きより後の閉じがないため追加操作は不可能で、手数は0か1の最小値。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-optional-point-flip-before-run-contraction"></a>

## 内部ビット高々1回反転後の極大同値区間単位の縮約結果列挙

二進語の内部位置を高々1つ反転し、各等文字ランを1文字に縮約して得る相異なる語を求める。

- **API:** `binary_run_signatures_after_optional_internal_flip(s)`。空語の唯一の長さは0。結果語の明示展開は不要。
- **根拠:** 内部の1字を反転して変化するのは両隣との境界だけ。同じ3字の中央なら境界が2増え、両隣が同じで中央だけ違えば2減り、他は不変。先頭字は固定なので縮約長が同じなら結果全体も同じになる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/OneWayCopyAndRunGrammar.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(shortest_parallel_left_copy("abc","aaa")->rounds==2);
    assert(minimum_nonpalindromic_partition("abba")->size()==2);
    assert(minimum_double_one_slides("011","110")==1);
    assert(minimum_length_with_one_acronym({"to","be","or","not","to","be"}).length==12);
    assert(minimum_value_of_joined_radix_digits("11311",16)->minimum==475);
    assert(split_at_self_filtered_echo("ababacacbbcc")==8);
    assert(undo_successive_left_median_erasure("logva")=="volga");
    assert(rotations_with_most_equal_runs("abbc").blocks==4);
    assert(erase_nested_subsequence_until_none("(()())").size()==4);
    assert(binary_run_signatures_after_optional_internal_flip("010").size()==2);
}
~~~
