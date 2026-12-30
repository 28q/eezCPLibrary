---
title: 文字頻度・同字連続長・分割と置換の最適化
documentation_of: ../../daily/string/LetterFrequencyEditProfiles.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-largest-gap-of-two-present-letter-frequencies"></a>

## 区間にともに現れる2字の個数差を最大化する

英小文字列から連続部分語と相異なる2字を選ぶ。両字がその部分語に現れるという条件で個数差の最大値を求める。

- **API:** `maximum_two_present_letter_gap(s)`。他の文字の存在は差に影響しない。
- **根拠:** 順序付き文字対を固定して出現を+1と−1にする。右端までに両字が入る左端の上限は両者の直近位置の小さい方。そこまでの累積値の最小を保持すると最大差となる左端を復元できる。
- **計算量:** 異字数 $D$ で $O(D^2N+26^2)$ 時間、$O(N)$ 空間。

<a id="text-three-double-block-inventory-no-triples"></a>

## AA・BB・AB の個数上限で AAA・BBB を含まない最長連結列

AA・BB・ABの各在庫に対し、任意個の片を連結しAAAもBBBも含まない最長語を求める。

- **API:** `longest_triple_free_block_word(x,y,z)`。片の内部は反転できない。
- **根拠:** AAが末尾でないなら直後はBBしか選べず、先頭でないBBの直前もAAに限る。従ってAAとBBの使用量差は高々1。それらを対で繰り返して多い側を両端のどちらかに1つ足し、ABの全在庫も適切な端に置けば達成できる。
- **計算量:** 結果長 $L$ に対し $O(L)$ 時間、結果以外 $O(1)$ 空間。

<a id="text-block-chop-append-original-word-return"></a>

## 先頭の固定幅を捨て同じ幅を追記して元の語に戻す

各手で先頭 $k$ 字を消し末尾に任意の $k$ 字を追加する。元の語に戻るまでの正の最少手数を全ての幅について求める。

- **API:** `RevertByBlockChopIndex(s); minimum(k)`。$1\le k\le N$。追記内容を全て列挙する必要はない。
- **根拠:** 合計切除長が $d<N$ なら残った接尾辞と同じ長さの接頭辞が一致することが必要十分。そのような $d$ を接頭辞関数から印し、各幅の倍数で最初に一致するものを探す。全て切除できる手数は常に可能。
- **計算量:** 全幅の構築 $O(N\log N)$ 時間、$O(N)$ 空間。1照会 $O(1)$。

<a id="text-erase-first-of-each-symbol-round-profile"></a>

## 各文字の最左出現の一斉削除による各位置の削除操作番号

文字列に対し、各操作で残存する各文字の最左出現を同時に削除する。各元位置が何回目に削除されるかと最後の非空文字列を求める。

- **API:** `first_each_letter_erasure_rounds(s)`。空語の回数は0。各非空ラウンドを1から数える。
- **根拠:** ある文字の左から $j$ 個目は、前の $j-1$ 個が消えて初めて選ばれる。従って元位置順の出現順位が消滅時刻に等しく、最大時刻を持つ位置を元の順に読むと最後の語になる。
- **計算量:** $O(N)$ 時間、結果以外 $O(256)$ 空間。

<a id="text-fill-holes-to-minimize-equal-letter-pairs"></a>

## 等しい文字の位置対を最少にする辞書順最小の穴埋めを求める

英小文字と疑問符の語に対し、全ての穴を英小文字に変え、同じ字の位置対の総数を最小化し、同点なら辞書順最小語を求める。

- **API:** `least_filling_with_minimum_equal_pairs(s)`。元からある字は変更しない。
- **根拠:** 現在 $f$ 個ある字を足す増分は $f$。各字の増分列は単調なので、その時点で最小の増分から選ぶ。同じ増分なら若い字を選んでから、追加した全字を昇順に穴へ割り当てれば辞書順も最小になる。
- **計算量:** 穴数 $H$ に対し $O(N+26H)$ 時間。入力・結果以外 $O(26)$ 空間。

<a id="text-overwrite-aligned-blocks-to-periodic"></a>

## 固定長ブロックの相互コピーで全ブロックを等しくする最小操作回数

長さが $k$ の倍数の語を $k$ 字ずつ区切る。一つのブロックを別のブロックの内容で上書きし、全ブロックを等しくする最少手順を求める。

- **API:** `minimum_aligned_copies_to_periodic(s,k)`。添字は文字位置でなく0始まりブロック番号。空語の書込先は空。
- **根拠:** 最終ブロックは既存種類のどれか。既存の同一片は変えず、それ以外を1回ずつその片から上書きすればよい。よって最多出現のブロックを残し、同数なら辞書順で決める。
- **計算量:** ブロック数 $B=N/k$ で $O(N\log(B+1))$ 時間、$O(B)$ 空間（文字列を複製しない）。

<a id="text-minimum-histogram-flat-substring-partition"></a>

## 区間内の正の文字頻度が全て等しい最小連続分割

語に対し、片内に出た文字が全て同じ回数ずつ現れるような非空連続片に切り分ける最少片数を求める。

- **API:** `minimum_uniform_frequency_parts(s)`。現れない字は頻度比較から除外。空語は0片。
- **根拠:** 右端を固定し左へ伸ばして異字数・最大頻度を更新する。長さが異字数と最大頻度の積に等しいときに限り、全ての正頻度が最大値と一致する。有効区間で終わるDPの最少遷移を採る。
- **計算量:** $O(N^2+256N)$ 時間、$O(N+256)$ 空間。

<a id="text-delete-designated-positions-keep-subsequence"></a>

## 指定位置の任意部分集合を消して目標部分列を保つ最大削除数を求める

元語・目標語・削除を許す位置集合に対し、目標を部分列として残すように消せる指定位置の最大個数を求める。

- **API:** `maximum_removable_designated_letters(s,t,allowed)`。位置は一意。削除順序の指定はない。
- **根拠:** 削除する以外の指定位置は目標の埋込みに使われる分だけあればよい。各目標接頭辞を元語に埋めるときに消費する指定位置数の最少をDPで求め、指定位置総数から引く。
- **計算量:** $O(NM+N+M)$ 時間、$O(N+M)$ 空間。

<a id="text-length-filtered-long-press-source-count"></a>

## 各極大同字区間を短縮して得られる長さ下限付き相異なる文字列数

同じ文字の連続入力がそれぞれ1回以上に伸びて得られた語と下限 $K$ に対し、伸長前として可能な長さ $K$ 以上の異なる語の数を求める。

- **API:** `count_long_press_sources_with_length_floor(s,k,mod)`。長押し履歴でなく異なる元語のみを計数。法は正のuint32。
- **根拠:** 各元ラン長は対応する観測ラン長 $g$ に対し1から $g$ まで。全組合せ数から短いものを引く。各ランに1字割り当てた残りの追加数をDPとし、上限つき和をスライド窓で更新する。
- **計算量:** ラン数 $R$ として $O(N+R\max(0,K-R))$ 時間、$O(R+\max(0,K-R))$ 空間。

<a id="text-latest-unused-alphabet-mirror-pair-score"></a>

## アルファベット逆順対応文字の最も近い未使用先行位置との距離和

英小文字列を左から読み、各字のa↔z型の鏡文字が左に未使用であれば最も近い位置と組にする。得点として組の位置差の総和を求める。

- **API:** `pair_with_latest_unmarked_mirror(s)`。得点はuint64、超過時は例外。距離最大となる自由マッチングではない。
- **根拠:** 字ごとに未使用位置をスタックへ積む。鏡文字のスタック末尾が選ぶべき直近位置で、ペア成立時は双方を以後未使用集合に入れない。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/LetterFrequencyEditProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(maximum_two_present_letter_gap("aababbb")->gap==3);
    assert(longest_triple_free_block_word(2,5,1).word.size()==12);
    assert(RevertByBlockChopIndex("abacaba").minimum(3)==2);
    assert(first_each_letter_erasure_rounds("aabcbbca").final_nonempty=="ba");
    assert(least_filling_with_minimum_equal_pairs("a?a?")=="abac");
    assert(minimum_aligned_copies_to_periodic("leetcodeleet",4).overwrite.size()==1);
    assert(minimum_uniform_frequency_parts("fabccddg").size()==3);
    assert(maximum_removable_designated_letters("abbaa","aba",{0,1,2})==1);
    assert(count_long_press_sources_with_length_floor("aabbccdd",7)==5);
    assert(pair_with_latest_unmarked_mirror("aczzx").score==5);
}
~~~
