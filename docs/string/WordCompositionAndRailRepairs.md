---
title: 文字列の連結・二列交換・同字連続長の最大化
documentation_of: ../../daily/string/WordCompositionAndRailRepairs.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-maximize-minimum-letter-run-in-wildcard-word"></a>

## 各文字の最長連続長の最小値を最大化するワイルドカード補完

K 種類の文字とワイルドカード ? からなる列が与えられる。各 ? に一文字を割り当て、各文字の最長同字連続区間長の最小値を最大化する。

- **API:** `maximize_smallest_monochromatic_letter_run(s,k)`。aから始まる $1\le K\le18$ 種。現れない字の最長ランは0。
- **根拠:** 幅を固定すると各字1本ずつの互いに素な適合区間を取れることが必要十分。使用済みの字集合ごとに最小の終了位置を持ち、次の字の最早適合区間を割り当てる。幅について単調なので二分探索し、最後に親から配置を戻す。
- **計算量:** $O((KN+K2^K)\log(N+2))$ 時間、$O(KN+2^K)$ 空間。

<a id="text-equal-rows-through-prefix-suffix-swaps"></a>

## 先頭列の接頭辞と次列の接尾辞を同長交換して二列を一致させる

等長の英小文字列 $A,B$ で、$A$ の先頭と $B$ の末尾を同じ長さだけ交換できる。到達可能な共通語を一つ求める。

- **API:** `equal_rows_by_prefix_suffix_exchange(a,b)`。各切片内部の順序は交換で保たれる。
- **根拠:** 各 $i$ を $(A_i,B_{N-1-i})$ の向き付き対とみると操作は対列の接頭辞を逆順にし、各対を反転する。これは任意の並べ替え・向き選択が可能（末尾へ置く対を先頭へ運び、長さ1で向きを調整して所定位置へ反転）。共通語には鏡位置の対が逆向きに揃い、奇数個の型は中心の同字対だけであることが必要十分。
- **計算量:** $O(N+26^2)$ 時間、出力以外 $O(26^2)$ 空間。

<a id="text-compute-right-associative-unit-arrow-order"></a>

## 単位型と右結合の関数型から型の階数を求める

単位型 ()、括弧、矢印 -> から成る記法に対し、単位型の階数を0、関数型を $\max(\mathrm{ord}(A)+1,\mathrm{ord}(B))$ とした階数を求める。

- **API:** `order_of_unit_arrow_type(s)`。空白を含まない固定文法。任意の式評価・型推論はしない。
- **根拠:** 同じ括弧深さの矢印列では、最後の項以外の階数だけ1増やした値と最後の項の最大が答え。括弧でフレームを積み、閉じた値を外側の1項として受け取る。
- **計算量:** $O(N)$ 時間、括弧深さに比例する空間。

<a id="text-adjacent-reorder-equal-letter-batch-promotions"></a>

## 隣接交換と長さ K の同字区間の一段増加による列変換

英小文字列2本と幅 $k$ に対し、任意の隣接交換と同字が並ぶ幅 $k$ 区間の1段昇格で、一方を他方へ変えられるかを求める。

- **API:** `adjacent_reordering_with_equal_batch_promotions(s,t,k)`。$k>0$、zは昇格できない。返す数には交換手数を含まない。
- **根拠:** 交換が自由なので位置は頻度調整後に合わせられる。aから順に目標個数を確保し、余りが非負かつ $k$ の倍数ならその全てを次字へ渡す必要があり、同字を連続させれば実行できる。
- **計算量:** $O(N+26)$ 時間、$O(26)$ 空間。

<a id="text-least-deque-word-by-fixed-order-block-insertion"></a>

## 順番に来る単語を一つずつ両端のどちらかへ挿し最小語を作る

語片列に対し、入力順で各片全体を現在語の先頭または末尾に置いたときの辞書順最小の最終語を求める。

- **API:** `least_word_by_ordered_whole_piece_end_inserts(pieces)`。各片の文字順・処理順は固定。空片可。
- **根拠:** 同一段階の途中語は全て同長で、より小さい途中語へ同じ片を前または後に加えても大小は逆転しない。従って前段最小から2つの連結候補を比較するだけでよい。
- **計算量:** 各段階の総長を $L_i$ として $O(M+\sum_i L_i)$ 時間、最終長と片数に比例する空間。

<a id="text-force-equal-nearest-marker-distances"></a>

## 全ての空点を最寄りの二標識から等距離にする最少追加を求める

二種類の文字から成る列に対し、他方を標識へ置換できる。標識が2個以上あり、各非標識位置から最も近い2標識までの距離が等しくなる最少置換を求める。

- **API:** `force_equal_nearest_marker_distances(s,mark='s',other='u')`。2文字を区別。既存標識の撤去は不可。
- **根拠:** 両端には標識が必要。隣り合う標識の間の非標識は1個以下でなければ中点以外の点が生じる。この条件は十分でもあり、残せる非標識を元の各ランで1個おきに最大数残せばよい。
- **計算量:** $O(N)$ 時間、完成列以外 $O(1)$ 空間。

<a id="text-literal-template-separating-two-from-third"></a>

## 位置別文字制約で A,B に一致し C を除外するパターン構成

等長の英小文字列 $A,B,C$ に対し、各位置で1字の完全一致または特定字以外を指定するテンプレートを作り、前二語を受理し第三語だけを拒否する。

- **API:** `letter_template_accepting_two_rejecting_third(a,b,c)`。小文字はその字、大文字は対応する小文字以外を意味する。
- **根拠:** 第三語を拒否するには少なくとも1位置で第三語の字が前二語のどちらの字とも違う必要がある。その位置で第三語の字を否定し、その他の位置では両語を受理する指定を選べば十分。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-count-words-from-uniform-source-literal-a-replacements"></a>

## a→T の反復書換えで到達する相異なる文字列数・非有界判定

aを $N$ 個並べた語で、aの一つを同じ固定の非空語 $T$ に繰り返し置換できる。到達語が無限か、有限なら何通りかを求める。

- **API:** `count_a_replacements_from_uniform_source(n,replacement)`。有限時は $2^{\mathrm{power\\_of\\_two}}$ 通り。N文字の元語を実体化しない。
- **根拠:** 空の元語または置換がaなら不変。置換語にaがあり長さが2以上なら無限に長くなる。aがなければ元の各位置で残すか置換するかのみで、出力中のaと固定長の非a片から選択が一意に読み取れる。
- **計算量:** $O(|T|)$ 時間、$O(1)$ 空間。

<a id="text-fewest-equal-width-palindromes-by-bag-permutation"></a>

## 同じ長さの回文に分けられるよう全文字を並べ替え最少個数を求める

文字列の全ての文字を自由に並べ替え、同じ正の長さの回文だけに分割する。片数を最小にする分割を一つ求める。

- **API:** `fewest_equal_length_palindromes_from_character_bag(s)`。空列の答えは0片。文字はバイト単位。
- **根拠:** 片数は全長の約数。偶数幅には全字が偶数個必要。奇数幅なら奇数個の字種をまず中心に置き、余る中心を同じ字の対を崩して埋めればよいので奇数頻度の字種数が片数以下で十分。残りの全対は各片の左右へ分配できる。
- **計算量:** $O(N+256)$ 時間、$O(N+256)$ 空間。

<a id="text-rotate-one-subsequence-to-form-identical-binary-twins"></a>

## 一部分列の巡回シフトによる同一二部分列への分割

二進列で増加順に選んだ位置の値だけを右へ1循環させる。その後、全位置を読み取る語が同じになる2本の部分列へ分割する手順を求める。

- **API:** `rotate_one_subsequence_to_create_binary_twins(s)`。空の回転位置列を許す。分割後に順序は変えない。
- **根拠:** 0と1の合計はそれぞれ偶数が必要。隣接2個ずつを組にすると不一致組は偶数個。これらで元の0・1を交互に1つずつ選び右循環すると全て選択ビットが逆になる。全組が一致するので、左右を別の部分列に渡せば十分。
- **計算量:** $O(N)$ 時間、$O(N)$ 出力空間。

## 使用例

~~~cpp
#include "daily/string/WordCompositionAndRailRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(maximize_smallest_monochromatic_letter_run("?????",2).width==2);
    assert(equal_rows_by_prefix_suffix_exchange("ab","ab"));
    assert(order_of_unit_arrow_type("(()->())->()")==2);
    assert(adjacent_reordering_with_equal_batch_promotions("abba","azza",2));
    assert(least_word_by_ordered_whole_piece_end_inserts({"a","ab","abc"}).word=="aababc");
    assert(force_equal_nearest_marker_distances("uuuu")->first==3);
    assert(letter_template_accepting_two_rejecting_third("a","b","c")=="C");
    assert(count_a_replacements_from_uniform_source(3,"ab").infinite);
    assert(fewest_equal_length_palindromes_from_character_bag("aabaac").size()==2);
    assert(rotate_one_subsequence_to_create_binary_twins("1010"));
}
~~~
