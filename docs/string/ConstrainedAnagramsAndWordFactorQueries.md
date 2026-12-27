---
title: 制約付きアナグラム・文字区間と反復の照会
documentation_of: ../../daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-anagram-equal-at-prime-multiple-slots"></a>

## 各素数の倍数位置を同字にする並べ替えを求める

語の文字を全て一度ずつ使う。各素数pについて、1始まりのpの倍数位置がいずれも同じ文字になる並べ方を一つ求める。

- **API:** `anagram_equal_on_prime_multiples(s)`。任意のバイト語。同じ文字数のまま並べ替える。
- **根拠:** Nの半分以下の素数pは共通の倍数2pで2と結ばれ、全ての合成数もその最小素因数を介して結ばれる。他は自由位置。この一成分を埋められる文字があれば十分。
- **計算量:** $O(N\log\log N)$ 時間、$O(N)$ 空間。

<a id="text-least-anagram-avoiding-an-abc-order-as-subsequence"></a>

## 指定順の3文字を部分列に持たない辞書順最小アナグラムを求める

英小文字の語とabcのある順列Tに対して、Tを部分列として含まない並べ替えのうち辞書順最小の語を求める。

- **API:** `least_lowercase_anagram_avoiding_abc_permutation(s,pattern)`。Tはa,b,cを各一度含む。
- **根拠:** 通常は整列語がそのまま最小。例外はTがabcで3文字とも存在する場合。最小化にはaを全て先頭に置くのが最善で、その後はどのbよりも前に全てのcが必要。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-sort-factors-and-delete-to-target-word"></a>

## 区間の昇順整列と削除で目標語に一致するか判定する

元の語で任意区間の昇順整列と任意1字削除を何度でも行える。目標語との一致可否を求める。

- **API:** `can_sort_factors_and_erase_to_word(s,t)`。ともに英小文字。
- **根拠:** 区間整列は隣接逆転解消の列と同値。次に必要なcの最左の出現は、それより前の大きい文字は越せるが小さい文字は越せない。これら小さい文字を捨て、cを確定する。遅いcを選んでも捨てる文字を減らせない。
- **計算量:** $O(N+26M)$ 時間、$O(N)$ 空間（Mは目標長）。

<a id="text-choose-ranged-digits-absent-as-subsequence"></a>

## 桁ごとの候補範囲から本文に部分列として出ない語を求める

各位置の下限・上限の間の数字を一つずつ選ぶ。できた語が本文の部分列ではないものを一つ求める。

- **API:** `absent_subsequence_with_digit_ranges(s,lo,hi)`。10進数字。範囲は閉区間で、上下限は等長。
- **根拠:** 選んだ語の最左埋め込み終点が最も遅くなるように次の数字を選ぶ。開始位置が遅いほど後続候補は減るため、この一状態が他の候補を支配する。出現がなければ残りは各下限でよい。
- **計算量:** $O(N+10M)$ 時間、$O(N+M)$ 空間。

<a id="text-transfer-two-stack-tops-to-break-equal-neighbors"></a>

## 二つの塔の頂上を移して同色隣接をなくす最少手数を求める

二列それぞれで末尾を頂上とする。一方の末尾をもう一方へ移す操作で、両列が各々同字隣接を持たなくなる最少手数を求める。

- **API:** `nearest_alternating_tower_split(a,b)`。空の塔も許す。色数は任意。
- **根拠:** 左塔と逆順の右塔を連結した語は不変で、一手は切れ目の移動に等しい。等しい隣接対は全て切れ目で分ける必要があるため、0個なら現状のまま、1個なら位置が確定、2個以上なら不可能。
- **計算量:** $O(N+M)$ 時間・空間。

<a id="text-mark-one-of-two-mirrored-slots-lexicographically"></a>

## 鏡像の二位置から毎回一方を塗り辞書順最小にする

Bで埋めたM文字の列と位置列を与える。指定位置か左右対称位置をAで上書きする操作を全て実行し、最小の語を求める。

- **API:** `lexicographically_mark_mirror_pairs(width,marks)`。位置は0始まり。既にAの位置へも書ける。
- **根拠:** 各鏡像対を触る操作は他の対に影響しない。一回以上なら小さい添字から塗り、二回以上なら両方塗るのが常に辞書順で最善。
- **計算量:** $O(M+N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-maximize-word-count-on-arithmetic-index-progressions"></a>

## 等差数列の添字で現れる最頻語の出現数を求める

英小文字列の等差数列の添字を正の公差で読み出す。全ての非空語の中で添字集合としての出現数が最大のものを一つ求める。

- **API:** `most_frequent_arithmetic_step_word(s)`。長さはINT_MAX未満。空入力は0と空語。
- **根拠:** 3字以上の等差出現は最初の2添字から公差が決まり、同じ語の異なる出現は異なる先頭2添字を持つ。従って1字・2字だけで最大を達成できる。左から直前までの各字数を使い全ての二字対を数える。
- **計算量:** $O(26N+26^2)$ 時間、$O(26^2)$ 空間。

<a id="text-detect-gapped-reembedding-of-queried-factor"></a>

## 区間の語を隙間のある部分列として取り直せるか判定する

本文の文字更新と半開区間照会を与える。その区間の語を、選んだ隣接添字の間に少なくとも一つ隙間のある部分列として同じ本文から取り直せるか求める。

- **API:** `GappedFactorEmbeddingIndex(s); set(i,c); move_endpoint(l,r)`。長さが2未満の区間は不可。任意のバイト語。
- **根拠:** 隙間があれば選択範囲の幅は区間長より大きいので、始点が元の左より左か終点が元の右端より右。逆に同字の該当端点だけを移せば実現できる。文字別の位置集合の両端を保存する。
- **計算量:** 構築 $O(N\log N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。

<a id="text-split-into-cv-or-cvc-syllables"></a>

## 子音母音または子音母音子音の音節へ一意に分ける

互いに素な母音・子音のバイト集合と語を与える。全体をCVまたはCVC音節に切る唯一の分割を求める。

- **API:** `split_cv_cvc_syllables(s,vowels,consonants)`。既定の母音ae、子音bcd。集合外の入力字があれば不可能。
- **根拠:** 末尾が母音なら最後はCV、子音ならCVCに限られる。固定した最後の音節を検証して外すことを繰り返すので、得られる分割が一意。
- **計算量:** $O(N)$ 時間、出力に $O(N)$ 空間。

<a id="text-count-core-words-tiling-with-one-neutral-letter"></a>

## 一種類の語片と中立文字だけで全体を覆える語片の種類数を求める

本文と中立文字を与える。同じ非空語片Tを一回以上使い、残りを中立文字一文字ずつにして全文を分割できるTを数える。Tが中立文字一文字そのものの場合は除く。

- **API:** `count_repeatable_word_with_neutral_fill(s,neutral)`。長さはINT_MAX未満。空語は0。
- **根拠:** 非中立字Q個のうち語片の持つ個数kはQの約数。各k字組の先頭から末尾が全て一致するか調べる。残る候補は語片の左右に付ける中立字数で、外側の余白上限と全ての組間の最小隙間が和の上限を与える。この格子点数を三角数の包除で得る。中立字だけの場合は長さ2以上が全て。
- **計算量:** $O(N\tau(Q))$ 時間、$O(Q)$ 空間（$Q>0$、$\tau$ は約数個数）。$Q=0$ は $O(N)$ 時間。

## 使用例

~~~cpp
#include "daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(can_sort_factors_and_erase_to_word("cba","ac"));
    assert(nearest_alternating_tower_split("BRBB","RBR")->moves==1);
    GappedFactorEmbeddingIndex idx("aab");
    assert(idx.move_endpoint(1,3)->second==0);
    assert(count_repeatable_word_with_neutral_fill("aaaa")==3);
}
~~~
