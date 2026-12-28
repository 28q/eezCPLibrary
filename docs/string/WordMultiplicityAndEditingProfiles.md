---
title: 文字の重複度・区間の数え上げと編集範囲
documentation_of: ../../daily/string/WordMultiplicityAndEditingProfiles.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-best-distinct-letter-extractions-by-global-frequency"></a>

## 相異なるK文字を抜き出すとき頻度和が最大の取り方を数える

文字列から異なるK文字を部分列として選ぶ。選んだ各文字の元の出現数の和を最大にし、その値と最適な添字集合の個数を求める。

- **API:** `count_best_distinct_letter_extractions(s,k)`。バイト列。K=0は空部分列一通り。
- **根拠:** 頻度の上位K種類が最善で、同点の境界のみ組合せが残る。各種類から添字を一つ選ぶ方法数は出現数の積。選んだ添字は順序を一意に定める。
- **計算量:** アルファベット幅A=256として $O(N+A^2)$ 時間、$O(A)$ 空間。

<a id="text-count-words-capable-of-covering-letter-quotas-after-reordering"></a>

## 並べ替えて必要な多重度を覆える長さNの語を数える

A種類の文字を使い、指定文字別の必要個数を全て満たす長さNの語を数える。これは並べ替え後に対象語を連続して含められる条件に等しい。

- **API:** `count_words_covering_letter_inventory(n,alphabet,required)`。Aは0～256。requiredは異なるラベルごとの正の必要数。必要総量がNを超えれば0。状態数は百万まで。
- **根拠:** 各指定文字の出現数を必要個数で打ち切った直積状態を用いる。未指定文字はどれを末尾に付けても状態が変わらないため、種類数を掛ける。
- **計算量:** 状態数 $S=\prod_i(q_i+1)$、指定数Dとして $O(NS(D+1))$ 時間、$O(S+D)$ 空間。

<a id="text-longest-uniform-factor-with-at-least-k-overlapping-starts"></a>

## K箇所以上で重なってよい同字連続語の最長を求める

本文中のK個以上の異なる開始位置で現れる、単一文字の繰り返しだけからなる部分語の最大長を求める。

- **API:** `longest_uniform_factor_with_k_starts(s,k)`。長さはINT_MAX未満。Kは正。
- **根拠:** 長さhの極大ランは候補長Lの開始位置をmax(0,h−L+1)個もつ。同一文字のランで合計した数がKに達するかはLについて単調。
- **計算量:** $O((N+256)\log N)$ 時間、$O(N)$ 空間。

<a id="text-count-binary-factors-with-ones-at-least-squared-zeros"></a>

## 1の個数が0の個数の二乗以上になる区間を数える

二進列の非空な連続区間で、1の個数が0の個数の二乗以上のものを数える。

- **API:** `count_factors_dominating_squared_zeros(s)`。長さはINT_MAX未満。
- **根拠:** 左端と含む0の個数zを決めれば可能な右端は連続区間である。必要長は $z^2+z$。0の位置に直接飛び、必要長が残りを超えた時に打ち切る。
- **計算量:** $O(N\sqrt{N})$ 時間、$O(N)$ 空間。

<a id="text-count-vowel-balanced-factors-with-divisible-cross-product"></a>

## 母音数と子音数が等しく積がKの倍数である区間を数える

英小文字列について母音とそれ以外が同数で、その双方の個数の積がKの倍数となる非空区間を数える。

- **API:** `count_balanced_vowel_factors_with_product_multiple(s,k)`。母音はaeiou。1≤K≤1000、長さはINT_MAX未満。
- **根拠:** 母音数と子音数の差を接頭和にする。共通個数xの二乗がKで割り切れる条件は、二乗がKの倍数となる最小正整数dの倍数であることと同値（各素因数の必要指数で確認）。長さは2dの倍数なので接頭差と添字剰余が両方一致する端点を数える。
- **計算量:** $O(K+N\log N)$ 時間、$O(N)$ 空間。

<a id="text-count-factors-covering-all-vowels-with-exact-consonant-budget"></a>

## 全母音を含み子音がちょうどK個の区間を数える

英小文字列の非空区間のうちaeiouを全種類少なくとも一度含み、それ以外がちょうどK個のものを数える。

- **API:** `count_factors_with_all_vowels_and_k_other(s,k)`。Kは非負。長さはINT_MAX未満。
- **根拠:** 右端を固定する。高々K個の子音という条件は左端の下限、五母音の直近位置の最小は左端の上限になる。両者の交差の長さを足し、高々K−1を引く。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-count-factors-having-a-letter-at-least-k-times"></a>

## いずれかの文字がK回以上現れる区間を数える

本文の非空な部分文字列で、少なくとも一種類の文字がK回以上現れるものを開始終了位置の組として数える。

- **API:** `count_factors_with_a_kfold_letter(s,k)`。バイト語、Kは正、長さはINT_MAX未満。
- **根拠:** 新しい右端の文字だけがしきい値を越えうる。左端を進めて全ての頻度をK未満に戻すと、それより前の左端を選ぶ場合がちょうど条件を満たす。
- **計算量:** $O(N)$ 時間、$O(256)$ 空間。

<a id="text-group-words-by-independent-even-and-odd-rotations"></a>

## 偶奇位置ごとの独立回転で同値な語を分類する

各語の偶数位置と奇数位置の部分列をそれぞれ独立に巡回移動できる。互いに移れる語に同じグループ番号を付ける。

- **API:** `group_independent_parity_rotations(words)`。各語の長さは異なってよい。空の側は空の正規形。
- **根拠:** 二つの偶奇列を分離し、それぞれ最小巡回語に正規化する。二つの正規形が両方等しい場合に限り独立回転で相互に移れる。
- **計算量:** 総長L・語数D・最大長Wで $O(L+D(W+1)\log(D+1))$ 時間、$O(L+D)$ 空間。

<a id="text-decompose-positionwise-word-patch-into-disagreements"></a>

## 文字が異なる箇所だけを覆う極大な修正区間へ分ける

等長の二語に対し、全位置が不一致で隣の一致位置を含まない極大な半開区間を、左から全て求める。

- **API:** `mismatch_patch_intervals(source,target)`。挿入や削除を伴うアラインメントは行わない。
- **根拠:** 左から最初の不一致で区間を開き、次の一致（または末尾）の直前まで含める。次に再開した時には間に一致点があるので、得られる分割は一意で最少個数。
- **計算量:** $O(N)$ 時間、区間数Hに対し出力 $O(H)$ 空間。

<a id="text-longest-factor-palindromic-after-exactly-one-erasure"></a>

互換用の見出しです。現在のカタログでは [統合先の解説](BinaryRepairsAndIndexedRewrites.hpp.html#text-longest-factor-palindrome-after-one-erasure) に一本化しています。旧APIとこのリンク先は引き続き使えます。

## ちょうど一文字消すと回文になる最長の連続区間を求める

本文の非空な一区間を選び、ちょうど一文字を消して残りが回文となる条件で区間長を最大化する。

- **API:** `longest_factor_palindromic_after_one_erasure(s)`。長さはINT_MAX未満。1字を消して空になる場合も回文とする。
- **根拠:** 各長さについて通常の回文と一字削除可能の二状態を持つ。端を消すなら残りが通常回文、内部を消すなら両端が一致して内部が一字削除可能。長さ1と2の差しか使わないので帯を使い回す。
- **計算量:** $O(N^2)$ 時間、$O(N)$ 空間。

<a id="text-retain-common-columns-sorting-each-word"></a>

## 共通の列削除で各語を行内非減少にする

同じ長さの語が複数ある。全語で同じ位置を削除し、各語がそれぞれバイト昇順（同値可）となるようにする。残せる列数が最大となる列番号を求める。

- **API:** `longest_common_columns_sorting_each_word(rows)`。保持列番号の狭義昇順列。最少削除数は元の幅と保持数の差。符号なしバイト順。空の行集合は空を返し、幅が不一致なら例外。行どうしの辞書順は問わない。
- **根拠:** 列iの直前に保持できる列jは、j<iかつ全行で列jの文字が列i以下となるものに限る。この関係は推移的なので、最後の列ごとの最長長と一つ前の列を記録すれば最適解を復元できる。
- **計算量:** 行数H・列数Wで $O(HW^2+H)$ 時間、入力以外 $O(W)$ 空間。
- **出典:** [LC960](https://leetcode.com/problems/delete-columns-to-make-sorted-iii/)。

## 使用例

~~~cpp
#include "daily/string/WordMultiplicityAndEditingProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::string> rows = {"babca","bbazb"};
    assert(longest_common_columns_sorting_each_word(rows).size()==2);
    assert(count_factors_dominating_squared_zeros("00011")==5);
    assert(count_factors_with_all_vowels_and_k_other("aeiou",0)==1);
    auto p=longest_factor_palindromic_after_one_erasure("zzabba");
    assert(p.second-p.first==5);
}
~~~
