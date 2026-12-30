---
title: 十進・二進語の変換と分割
documentation_of: ../../daily/string/DecimalAndBinaryWordChanges.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-nearest-other-palindrome"></a>

## 数値差が最小の別の十進回文を求める

非負整数の正規十進表記に対し、自身とは異なる非負回文のうち数値差の絶対値が最小のものを求める。

- **API:** `nearest_other_decimal_palindrome(s)`。機械整数で表せない桁数も可。余分な先頭ゼロや数字以外は invalid_argument。
- **根拠:** 同じ桁数の回文は先頭半分と同じ順序に並ぶ。入力の先頭半分、1小さい値、1大きい値を鏡写しにし、桁数が変わる両端（9の連続と1…01）も比較すればよい。
- **計算量:** 十進桁数 $N$ に対し $O(N)$ 時間・空間。

<a id="text-descending-unit-decimal-cuts"></a>

## 1ずつ減少する数列へ十進文字列を切断

十進文字列に対し、先頭ゼロを許して、ちょうど1ずつ減少する非負整数2個以上の列へ分割できるか求める。

- **API:** `descending_unit_decimal_cuts(s)`。数字以外・空列は invalid_argument。構成した各片の元の先頭ゼロを保つ。
- **根拠:** 最初の切れ目を全て試す。次の値は直前から一意で、正なら先頭ゼロ全部の直後に正規表記が必要。次が0なら残りはすべて0でここが最終片となる。
- **計算量:** 保守的に $O(N^3)$ 時間、$O(N)$ 空間。

<a id="text-prime-head-decimal-segments"></a>

## 素数数字で始まり非素数数字で終わる分割数

数字列と片数・最短片長に対し、各片の先頭が2,3,5,7で末尾がそれ以外となる分割の通り数を求める。

- **API:** `prime_head_decimal_partitions(s,k,min_len)`。空列は k=0 のみ1通り。最短長は正。
- **根拠:** 前段の開始候補は、終端を右に1つ進めるたび最短長の制約を初めて満たす位置だけ加えればよい。開始文字を検査した累積和を非素数末尾にだけ置く。
- **計算量:** $O(KN+N)$ 時間、$O(N)$ 空間。

<a id="text-binary-increment-halve-steps"></a>

## 奇数 +1・偶数 /2 の反復で1に達する操作回数

正整数の二進表記に対し、偶数を2で割り奇数に1を加える規則で1に至る手数を求める。

- **API:** `binary_increment_halve_steps(bits)`。先頭1の二進語のみ。手数が size_t 超なら overflow_error。
- **根拠:** 最下位から処理すると現在ビットと繰り上がりの和が1のときだけ加算が必要で、各非最上位ビットには必ず1回の半減が必要。最後に残る繰り上がりも数える。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-binary-two-rule-maximum"></a>

## 00→10 と10→01 の反復書換えによる辞書順最大二値列

二進列に対し、00を10にする操作と10を01にする操作を任意回用いて得られる辞書順最大列を求める。

- **API:** `maximal_binary_pair_rewrite(s)`。非二進列は invalid_argument。
- **根拠:** 左端の0と後続の0を10→01で隣接させ、00→10で左端の0を1位置右へ進める。0は1個減りこの操作を反復できる。逆に0を減らす1回につき最初の0は高々1つしか右へ動かず最後の0は消えないので、構成結果が上界を達成する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-middle-bit-mirror-word"></a>

## S→S 1 reverse(not S) の反復による指定位置のビット

0から始め、現語・1・現語の逆順補数を連結する規則を段階的に適用した語に対し、指定位置のビットを求める。

- **API:** `reflected_inverted_word_bit(level,k)`。初期語を第1段、位置 k は1始まりの uint64_t。範囲外は out_of_range。
- **根拠:** 中央は1、左半分は前段。右にいれば鏡位置へ移り補数フラグを反転。表現可能な照会位置は第64段の範囲に収まるため、それ以降の段を飛ばせる。
- **計算量:** $O(\min(64,\mathrm{level}))$ 時間、$O(1)$ 空間。

<a id="text-unequal-digit-halves-game"></a>

## 十進各桁への交互代入で前半・後半の桁和が異なるゲームの勝敗

偶数長の十進数字列の一部が未定である。二人が交互に任意の未定位置へ0,…,9の整数を代入する。前半と後半の桁和が異なれば先手の勝利とするとき、最善プレイの勝敗を判定する。

- **API:** `unequal_halves_game_first_wins(s)`。後手は桁和を等しくしたい。奇数長・不正文字は invalid_argument。
- **根拠:** 穴が奇数なら最後の先手が和をずらせる。偶数なら左右に1つずつの穴は同じ数字の応答で、片側の2穴は和9の応答で相殺できる。既知の左和−右和を $d$、左右の穴数の差を $h$ として $2d+9h=0$ の場合だけ後手が相殺を維持できる。それ以外では先手が符号に沿って左を9または右を0（負なら逆）にし、後手の修正でも符号を消せない。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-maximum-digit-supply-palindrome"></a>

## 与えられた桁の一部から最大の回文数を組み立てる

空でない十進桁の袋に対し、一部または全部を任意順に使い、先頭ゼロのない最大の回文数を求める。

- **API:** `greatest_digit_bag_palindrome(digits)`。0単独は可、空出力は不可。不正な桁は invalid_argument。
- **根拠:** 非零の対があれば可能な全対を使うことが桁数最大。左半分を降順にし、余った最大の桁を中央へ置く。左に非零対を置けなければ0の対も使えない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-three-equal-onecount-splits"></a>

## 1の個数が等しい3連続区間への二値列分割数

二進列に対し、1の個数が等しい3個の非空連続片へ切る方法数を求める。

- **API:** `three_equal_onecount_splits(s)`。空列・長さ2以下は0。非二進列は invalid_argument。
- **根拠:** 全て0なら内部境界を2個選ぶ。1があるなら全個数の3分の1と3分の2に達する境界数の積で、両境界は必ず正しい順に並ぶ。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-single-global-digit-remap-extremes"></a>

## 同じ桁の一斉置換で得られる数の最大差

正整数の十進表記に対し、1種類の桁の全出現を1種類に置換して得られる正規表記の最大・最小とその差を求める。

- **API:** `nonzero_digit_remap_extremes(s)`。最大側と最小側は独立に置換を選ぶ。恒等置換可。先頭ゼロや0全体は禁止。
- **根拠:** 最大化では最初の9でない桁を全て9にする。最小化では先頭が1でないならその桁を1へ、先頭が1なら最初の0/1以外の桁を0へ変える。最初に変わる位置が数値の比較を決める。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/DecimalAndBinaryWordChanges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(nearest_other_decimal_palindrome("1000")=="999");
    assert(descending_unit_decimal_cuts("050043"));
    assert(prime_head_decimal_partitions("23542185131",3,2)==3);
    assert(binary_increment_halve_steps("1101")==6);
    assert(maximal_binary_pair_rewrite("000110")=="111011");
    assert(reflected_inverted_word_bit(4,11));
    assert(!unequal_halves_game_first_wins("5023"));
    assert(greatest_digit_bag_palindrome("444947137")=="7449447");
    assert(three_equal_onecount_splits("10101")==4);
    assert(nonzero_digit_remap_extremes("555").difference=="888");
}
~~~
