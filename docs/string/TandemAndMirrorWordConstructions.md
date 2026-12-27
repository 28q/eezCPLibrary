---
title: 鏡映と反周期・二語の共有・交互語片の構成
documentation_of: ../../daily/string/TandemAndMirrorWordConstructions.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-short-common-superword-of-two-of-three-binaries"></a>

## 三つの二進語のうち二つを含む短い上位列を作る

長さ $2N$ の二進語が三つ与えられる。うち二つを部分列として含む長さ $3N$ 以下の語を作る。

- **API:** `bounded_superword_for_two_of_three_binary_words(words)`。偶数長・等長。これは最短化問題ではない。
- **根拠:** 各語はどちらかのビットをN個以上含む。多数派が共通の二語を選び、そのビット同士を出現順に重ね、間の文字は全て書く。少なくともN回の重ね合わせで上限を満たす。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-exact-tiling-by-oriented-ab-and-singletons"></a>

## 指定数のA・B・AB・BAで元の語を分割できるか判定する

二文字語を区切り、一文字のA,Bおよび向き付き二文字AB,BAの個数を、与えられた四つの値に正確に一致させられるか判定する。

- **API:** `tile_with_prescribed_oriented_digraphs(s,a,b,ab,ba)`。非負個数。文字総数が合わなければ不可。
- **根拠:** 極大交互区間の長さが奇数なら床半分個まで両向きを任意配分できる。偶数長2hは先頭の向きだけならh個、混ぜるならh−1個まで。利得1の専用区間をhの小さい順に取り、残りを自由枠で満たす。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-dyck-word-avoiding-one-bracket-literal"></a>

## 指定された括弧列を含まない倍長の正しい括弧列を作る

長さ $N$ の括弧語を部分文字列として含まない、長さ $2N$ の正しい括弧列を一つ求める。

- **API:** `avoid_a_literal_in_double_length_dyck_word(s)`。空の禁止語は全語に含まれるので不可。
- **根拠:** 全開き後に全閉じの語と、開閉交互の語を試す。両方の連続部分語は長さ2以下（交互で同時に非増減の切替は高々一度）。長さ2で共通の ()、長さ1の各字は全ての非空の正しい括弧列に必ず現れる。
- **計算量:** $O(N)$ 空間、標準文字列検索込み最悪 $O(N^2)$ 時間。

<a id="text-least-possible-bidirectional-anagram-ceiling"></a>

## 正順と逆順のうち大きい方が最小となる並べ替えを求める

文字袋を並べ替え、得た語とその逆転語の辞書順最大値をできるだけ小さくする。その最小値を求める。

- **API:** `least_bidirectional_anagram_ceiling(s)`。符号なしバイト順、空語を許す。
- **根拠:** 最小字の対は両端に置くのが最善。最小字が一つ余り、他に二種類以上あれば次の最小字を大きい側の先頭へ全て寄せ、残りを昇順、余りを末尾にするのが最善。一種類だけなら余りを中央に近付け、逆読みで遠い側を返す。
- **計算量:** $O(N+256)$ 時間・空間。

<a id="text-construct-word-with-odd-substring-occurrences"></a>

## 現れるどの部分語も出現数が奇数になる語を作る

長さ $N$ を与える。非空の異なる各部分文字列の出現回数が全て奇数である語を構成する。

- **API:** `word_with_only_odd_substring_multiplicities(n)`。空入力には空語。
- **根拠:** 長さhとh−1のa列を一つまたは二つの固有文字で区切る。固有文字を含む部分語は一意。aのみの部分語は二つのランの寄与の和が奇数で、長い方にのみ収まる最大長も1回。
- **計算量:** $O(N)$ 時間・出力空間。

<a id="text-wildcard-tandem-maximal-factor-completion"></a>

## ワイルドカードを埋めてタンデム反復になる最長区間を求める

一文字ワイルドカードを含む語に対して、同じ語を二回つないだ形にできる最長の連続区間を求め、反復の片側も構成する。

- **API:** `longest_wildcard_tandem_factor(s,wild,fill)`。各ワイルドカードは独立。fillは両文字未定のとき使用する。
- **根拠:** 半長dを大きい順に調べ、d字ずらした各対が同字または未定かを連続個数で追う。d組連続なら対が重ならずすべて独立に埋められる。
- **計算量:** $O(N^2)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-shortest-periodic-root-after-one-substitution"></a>

## 高々一字を変更し完全反復にしたときの最短の基語を求める

高々一箇所の置換を行い、元語を同じ基語の整数回の繰り返しにする。可能な最短の基語を一つ求める。

- **API:** `shortest_period_after_one_substitution(s)`。基語自体を返す。末尾の半端な反復は許さない。
- **根拠:** 基語長はNの約数。二ブロック以上なら高々一字の不一致が触れないブロックが最初の二個の中にあり、それを基語に選べる。長さ昇順に両候補の総不一致数を検査する。
- **計算量:** 約数個数を $D$ として $O(\sqrt N+DN)$ 時間、$O(D)$ 補助空間。

<a id="text-common-prefix-spectrum-of-contiguous-partitions"></a>

## 連続分割の各個数に対する最長共通接頭辞を求める

文字列をちょうど $k$ 個の非空区間に分割する。分割片全ての共通接頭辞長を最大化した値を、全ての $k$ で求める。

- **API:** `maximum_common_prefix_for_each_partition_count(s)`。空入力では添字0のみ。
- **根拠:** 長さdが可能なのは元語の先頭d字がk回非重複で出現するとき。最初から最早出現を順に選び、隙間を前の片に付ければ分割になる。Z値を閾値以上にしながら位置集合を更新し、各dで最大回数を求めて下のkに伝播する。
- **計算量:** $O(N\log^2 N)$ 時間、$O(N)$ 空間。各dの採用回数の和は調和級数で $O(N\log N)$。

<a id="text-minimum-arbitrary-swaps-to-avoid-all-mirror-equalities"></a>

## 全ての鏡位置を異字にする任意交換の最少回数を求める

任意の二文字を交換できる。全ての位置で向かい側の文字と異なる語にする最少交換回数を求める。

- **API:** `minimum_swaps_to_derange_mirror_pairs(s)`。奇数長と最大頻度が半長を超える場合は不可。
- **根拠:** 同字の不良対をL個、最多種類をM個とする。一手で直せるのは二対、同じ種類なら一対まで。異なる種類の不良対を交換で同時に直し、最後に残った一種類にはその字を含まない良好対を使う。頻度上限から十分あるので最大値 $\max(\lceil L/2\rceil,M)$ が達成される。
- **計算量:** $O(N+256)$ 時間、$O(256)$ 空間。

<a id="text-common-glob-with-bounded-star-literal-ratio"></a>

## 二語に共通して一致し星の数が文字数以下の型を作る

二語に一致するワイルドカード型で、任意長記号の星がリテラルの個数以下であるものを一つ求める。

- **API:** `common_pattern_with_no_more_stars_than_letters(a,b)`。入力は星を含まない。星は空語にも一致。
- **根拠:** 先頭または末尾が共通なら一字を固定できる。どちらも違うと型の両端は星で、リテラルが全て孤立すると星が一個多くなる。従って共通の二連字が必要十分であり、その両側を星にする。
- **計算量:** 総長N、異なる二連字数Dとして $O(N\log(D+1))$ 時間、$O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/string/TandemAndMirrorWordConstructions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(least_bidirectional_anagram_ceiling("abbb")=="bbab");
    assert(minimum_swaps_to_derange_mirror_pairs("abba")==1);
    assert(shortest_period_after_one_substitution("abaaa")=="a");
    assert(tile_with_prescribed_oriented_digraphs("ABAB",1,1,0,1));
}
~~~
