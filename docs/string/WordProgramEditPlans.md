---
title: 連結で生じる部分語・スタック編集・辞書順の構成
documentation_of: ../../daily/string/WordProgramEditPlans.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-factor-universality-after-word-concatenations"></a>

## 既存の二進語を連結するたび全パターンが出る最大長を求める

初期二進語と、以前の二語を連結して追加する操作列に対し、各新語に長さ $k$ の全二進語が連続部分文字列として現れる最大 $k$ を求める。

- **API:** `binary_factor_universality_of_concats(seeds,joins,maximum_width)`。参照は初期語を先に並べた0始まり。領域上限は既定19、最大23。理論上必要な幅が上限超過なら推測せず例外。
- **根拠:** 全ての節点を通じ、異なる長さ $k$ 部分語は初期総長 $T$ と、連結数 $Q$ による $Q(k-1)$ の和以下。これが $2^k$ 未満ならその長さは不可能。幅の上限 $K$ を決め、各語の出現ビット集合と両端だけを保持する。連結では両集合と境界にまたがる部分語を合わせる。
- **計算量:** 初期語数 $B$、ビット集合の64ビット語数 $W=O(1+2^K/64)$ として $O(TK+(B+Q)W+QK^2)$ 時間、$O((B+Q)(W+K))$ 空間。

<a id="text-skip-minimum-keys-for-stack-output"></a>

## バックスペース付き入力の一部を飛ばして表示を一致させる

英小文字キーと末尾消去キーからなる列に対し、空表示で消去することなく、目標語を表示するため無視すべきキーの最少個数を求める。

- **API:** `minimum_skipped_keys_for_stack_output(keys,target)`。ピリオドが末尾1字の消去を表す。
- **根拠:** 最後まで残る字の間を独立に考えると、その中で保持できる最多の相殺文字対は通常のスタック対応で作れる。未対応字は対応対の内側には残らず、保持位置は元から連続する正しい相殺ブロックに分かれる。従ってDPで1キーを捨てる、目標字を保持する、入力字と対応消去までの区間を丸ごと使う、の3遷移で足りる。
- **計算量:** 入力長 $N$、目標長 $M$ で $O(NM+N+M)$ 時間、$O(N)$ 空間。

<a id="text-count-deque-prefix-target-histories"></a>

## 前後への1文字追加で目標が接頭辞になる操作履歴を数える

元語を先頭から0文字以上使用し、読むたびにデックの前か後ろへ追加するとき、完成語が指定接頭辞を持つ操作列の個数を求める。

- **API:** `count_deque_builds_with_prefix(s,t,mod)`。初手で同じ字になる前側・後側の選択も別に数える。空目標なら0手も含む。
- **根拠:** 生成目標のうち指定接頭辞を越えた位置は自由字とする。長さ $d$ の配置区間を最後に増やした側で分け、元の第 $d$ 字と端の制約が一致すれば一つ短い状態を加える。先頭0から埋めた全ての停止長の個数を合計する。
- **計算量:** $O(N^2)$ 時間、$O(N)$ 空間。

<a id="text-count-adjacent-dictionary-word-pairs-at-boundaries"></a>

## 辞書二語が隣り合って現れる出現数を境界別に求める

本文と辞書に対し、各切れ目で左の辞書語の末尾と右の辞書語の先頭が接する順序対の個数を求める。

- **API:** `dictionary_pair_counts_by_seam(s,words)`。非空の英小文字辞書。重複登録した語は別ID。1箇所の個数がuint64を超えれば例外。
- **根拠:** 各Aho–Corasick状態について失敗辺をたどる先までの終端ID数を集約すれば、本文の各終点に合う辞書語数を線形走査で得る。左右反転した本文と辞書でも同様に開始数を求め、各境界で二数を掛ける。
- **計算量:** 総辞書長 $T$、本文長 $N$、両オートマトンの状態数合計 $V$ で $O(N+T+26V)$ 時間・空間。

<a id="text-three-editable-disjoint-subsequence-words"></a>

## 3語の末尾を編集しながら本文の重ならない部分列にできるか求める

固定本文と、三つの目標語への末尾追加・末尾削除列に対し、三語を本文内で相互に位置を共有しない部分列として同時に取れるか逐次求める。

- **API:** `ThreeSubsequenceDisjointEditor(s,caps); push(lane,c), pop(lane), feasible()`。各語長の容量を指定し、満杯の追加・空語の削除は例外。英小文字、laneは0から2。
- **根拠:** 三語の各接頭辞長の組ごとに、必要な部分列を順序を保って混ぜたときの最短の本文消費長を記録する。末尾がどの語かの3択は次出現表で更新できる。追加後に変わるのは新しい1面のみ、削除では以前からの面を読むだけ。
- **計算量:** 構築 $O(26N+P)$ 時間・空間（$P$ は容量3軸の状態数）。追加は他の2軸の現在の状態数の積、削除と照会は $O(1)$。

<a id="text-arrange-ones-to-maximize-covered-factors"></a>

## 1の在庫を配置して1を含む部分区間を最多にする

長さ $N$ と1の個数 $m$ に対し二進語を自由に作るとき、少なくとも一つ1を含む非空連続部分区間の最大個数を求める。

- **API:** `count_maximum_windows_containing_one(n,m); maximize_windows_containing_one(n,m)`。在庫が長さを超えれば不可能、最大個数がuint64を超えれば例外。
- **根拠:** 除外するのは全0区間だけ。0の隙間長 $g$ の寄与 $g(g+1)/2$ は凸なので、長い隙間から短い隙間へ1個移して差を高々1にすると損失が最少。切れ目を長さ $g+1$ の群に分けると、異なる群から切れ目を1つずつ選ぶ組数を非負項だけで計算できる。
- **計算量:** 個数のみ $O(1)$ 時間・空間。最適語の明示構築 $O(N)$ 時間・空間。

<a id="text-poman-subtract-left-parenthesization-signs"></a>

## 左値を引く二分割の括弧付けで指定値を作る

英字を順に $1,2,4,\ldots$ とし、隣接した式の左・右値を「右から左を引く」で結合する。文字順のまま括弧付けして目標値を得られるか求める。

- **API:** `poman_parenthesization_signs(s,target)`。非空の英小文字。数値域はint64、先頭の自由項の絶対値総和に安全上限あり。
- **根拠:** 最後の字は正、直前は負。他の符号は自由に実現可能：先頭が負なら単項を左に取る。正なら最初の負までを左部分式とし、この正の列と最後の負は、内部を負の列と最後の正にして符号反転すればできる。残りに同じ構成を適用する。従って先頭の自由符号の一部を正にして所要和を作る問題であり、2冪なので大きい桁から可能なだけ取れる（同額の小さい桁の束と交換可能）。
- **計算量:** $O(N+26)$ 時間・空間。

<a id="text-least-suffixes-after-one-round-of-equal-pair-deletions"></a>

## 隣接同字対の一斉削除で各接尾辞を辞書順最小化する

語の各接尾辞に対し、元々隣り合う同字対を互いに重ならないよう選んで一斉に消した後の辞書順最小語を求める。

- **API:** `OneShotPairDeletionSuffixIndex(s); length(i), prefix(i,k), last_two(i)`。削除後に初めて隣り合った対を追加で消してはならない。索引位置は空接尾辞まで許す。
- **根拠:** 各元ランで残す個数はラン長と同じ偶奇。後続の最適語の先頭に同字が続く分を飛ばし、最初の相違字が現在字より大きい場合は全て残す。それ以外は最少個数を残す。この比較は先頭のラン節点から定数時間ででき、右から全ての接尾辞を共有表現で作る。
- **計算量:** 構築 $O(N)$ 時間・空間。長さ・末尾2字は $O(1)$、先頭 $K$ 字を出す時間は出力長に比例。

<a id="text-rearrange-to-maximize-palindromic-factor-count"></a>

## 全文を並べ替えて回文部分文字列の出現数を最大化する

語の全ての文字を任意に並べ替え、回文となる連続部分区間の個数を最大化する。

- **API:** `maximize_palindromic_factors_in_bag(s)`。区間の位置が異なれば同じ文字列でも別に数える。最大値がuint64に収まらなければ例外。
- **根拠:** 回文の両端は一致する必要があるので、各文字についてその出現から両端を選ぶ組数が上界。字を昇順にまとめて置けば同じ字の両端の間は全て同字になり、上界に達する。
- **計算量:** $O(N+256)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-minimum-right-rotations-to-repeated-letter-target"></a>

## 任意区間を右へ1回転する最少回数で目標語に一致させる

二語に対し、元語の任意の区間を1つ右へ循環させる操作を繰り返し、目標語に一致させる最少手数を求める。

- **API:** `minimum_right_rotations_to_word(s,t)`。文字袋の一致が必要。バイト文字、重複を許す。
- **根拠:** 一手は右にある1字を前へ運ぶ。両語を末尾から処理し、元字を有料で保留、両末尾の同字を無料で確定、目標末尾を同字の保留在庫から無料で確定、の3通りを試す。在庫は未処理目標と未処理元の文字数差で決まる。動かない字の右に元からいた字だけがその左へ移れる。逆にこの対応があれば目標を先頭から作り、保留した字のみを前へ運べる。
- **計算量:** $O(N^2+256N)$ 時間、$O(N+256)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordProgramEditPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::size_t>> joins{ {0,1} };
    assert(binary_factor_universality_of_concats({"01","10"},joins)[0]==1);
    assert(minimum_skipped_keys_for_stack_output("a.ba.b.","abb")==2);
    assert(count_deque_builds_with_prefix("abab","ba")==12);
    assert(dictionary_pair_counts_by_seam("aaa",{"a","a"})[1]==4);
    ThreeSubsequenceDisjointEditor ed("aba",{2,2,2}); assert(ed.push(0,'a')&&ed.push(1,'a')&&!ed.push(2,'a'));
    assert(count_maximum_windows_containing_one(4,0)==0);
    assert(poman_parenthesization_signs("ba",-1).has_value());
    assert(OneShotPairDeletionSuffixIndex("abcdd").prefix(0,5)=="abc");
    assert(maximize_palindromic_factors_in_bag("aba").first==4);
    assert(minimum_right_rotations_to_word("abc","cab")==1);
}
~~~
