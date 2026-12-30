---
title: 位置別許可文字・同字区間の編集・文字列入力最適化
documentation_of: ../../daily/string/WordInventoriesAndKeyboardPlans.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-minimize-numeral-over-injective-digit-assignments"></a>

## 記号から十進数字への単射割当による数値最小化

空でない記号列に対し、基数と記号から相異なる桁への対応を自由に選ぶ。先頭を0にできないときの最小の数を求める。

- **API:** `minimal_injective_symbol_numeral(s)`。基数は2以上。256種類のバイトを区別する。
- **根拠:** 使用する記号数以下には基数を下げられず、未使用の桁を残して基数を増やしても得しない。最上位から初出記号に最小の空き桁を与えるため、初出順の割当は1,0,2,3,…になる。
- **計算量:** $O(N)$ 時間、出力 $O(N)$ 空間。

<a id="text-query-dictionary-with-per-position-letter-sets"></a>

## 位置ごとに許した文字集合で辞書を絞る

等長の英小文字語の辞書に対し、各位置を単字または括弧に並べた選択肢で表すパターンに合う登録語数を求める。

- **API:** `PositionClassDictionary(n,words); count(pattern)`。同じ登録語は行ごとに数える。選択肢に長さ0や2の展開はない。
- **根拠:** 位置・文字別に該当する行のビット集合を持つ。各欄の候補の和集合を取り、すべての欄の間で積集合にすると残る行が一致語。
- **計算量:** 幅L、辞書D語、BをD/64の切上げ（最低1）、Pをパターン長とし、構築 $O(LD+LB)$、格納 $O(LB)$、照会 $O(LB+P+D)$ 時間。

<a id="text-equalize-many-word-runs-by-neighbor-replication"></a>

## 同字連続区間の伸縮で複数文字列を一致させる最小回数

隣の同じ文字一つを取り去るか、一文字をその場で複製できる。全ての語を同一語にするための総操作数の最小値を求める。

- **API:** `equalize_words_by_neighbor_replication(words)`。単独の一文字runは消せない。
- **根拠:** 連長圧縮後の文字列は不変なので異なれば不可能。一致すればrunごとに独立して、一つの目標長までの絶対差和を中央値で最小化できる。
- **計算量:** 総入力長L、語数Mで $O(L\log(M+1))$ 時間、$O(L+M)$ 空間。

<a id="text-compare-random-and-optimal-keyboard-occurrence-counts"></a>

## 独立文字抽出によるパターンの期待出現数と最大出現数

重複を許す文字多重集合から毎回独立一様に抽出して長さ N の文字列を得る。指定パターンの重複を許す出現数の期待値と最大値を求める。

- **API:** `random_keyboard_word_occurrences(keys,word,strokes)`。期待値はlong double。重なった出現も数える。
- **根拠:** 期待値は各開始位置の一致確率の和であり、各桁頻度の積が使える。最大詰込みは最長境界だけ重ねて繰り返す。これより短い開始間隔があればさらに長い境界があることになり矛盾。
- **計算量:** キーボード長K・語長Mで $O(K+M)$ 時間、$O(M)$ 空間。

<a id="text-beat-periodic-opponents-with-one-rps-program"></a>

## 周期的なじゃんけんの相手に一つの手順で全勝する

相手それぞれが巡回して出す手の列が既知のとき、一度も負けず全員に対して最初の非あいこで勝つ自分の手順を求める。

- **API:** `beat_all_periodic_rps_words(words)`。R/P/Sのみ。相手は全手順が明示された入力データである。
- **根拠:** 残っている相手が三手すべてを出すと何を出しても負ける。二種なら負けずに片側を除く手は一意、一種ならそれを倒して終了できる。各成功ラウンドで少なくとも一人消える。
- **計算量:** 相手数K・総入力長Lで $O(L+K^2)$ 時間、$O(K)$ 補助空間。

<a id="text-wrap-digits-to-match-their-nesting-depths"></a>

## 各数字が値と同じ深さになるよう括弧を最少追加する

十進数字列の順は変えず、各数字がちょうどその値の深さに置かれる正しい括弧列を、最少の挿入で構成する。

- **API:** `wrap_digits_at_prescribed_depths(s)`。数字以外を受け付けない。空列はそのまま返す。
- **根拠:** 隣り合う指定深さa,bの間には少なくとも絶対差だけの括弧が必要。差の向きに必要個数ちょうどを出し、両端の外側は深さ0とすれば達成できる。
- **計算量:** 入力と出力の長さの和に線形。

<a id="text-successor-concatenation-of-increasing-neighbor-integers"></a>

## 連続する正整数の連結で作れる次の十進数を求める

非負整数Yに対し、二つ以上の連続する正整数を昇順に連結してできる、Yより大きい最小の十進数を求める。

- **API:** `next_consecutive_decimal_concatenation(y)`。Yはuint64。結果の長さと辞書順で厳密に比較する。
- **根拠:** 項数固定では先頭整数を増やすと連結数は狭義増加するため二分探索可能。9999999999と10000000000を連結した21桁はすべての入力より大きく、22項以上は最小にならない。
- **計算量:** 入力桁数の上限20に対し、20通りの項数と各々高々34回の探索。可変の桁長Dで同じ列挙は $O(D^4)$ 桁処理、$O(D^2)$ 空間。

<a id="text-count-independent-copy-from-neighbor-spellings"></a>

## 各位置の自身または隣接文字の一斉コピーによる相異なる文字列数

各位置について元の同位置または左右隣の文字から独立に一文字を選ぶ。全位置の一斉置換で得られる相異なる文字列の個数を求める。

- **API:** `count_neighbor_copy_words(s,mod)`。コピー元は常に更新前の語。空語は一通り。
- **根拠:** 各位置の候補文字を最大3個から重複を除いて数える。各位置が独立で異なる結果は少なくとも一箇所で異なるため直積がちょうど答え。
- **計算量:** $O(N)$ 時間、$O(1)$ 補助空間。

<a id="text-maximize-prefix-length-sum-of-equal-sized-word-groups"></a>

## K 要素ごとの文字列グループ分けで共通接頭辞長の総和を最大化

辞書の各語は一度だけ使い、K語ずつのグループを作る。余りを残してよいとき、各組の最長共通接頭辞長の合計の最大を求める。

- **API:** `maximum_grouped_prefix_score(words,k)`。重複した語も別の項目として使える。K≥1。
- **根拠:** 接頭辞uによる1点を得られるのはその配下語数/Kの切捨て組まで。深い節から未使用語をK個ずつまとめれば、子で既に作った組も親の点を得るため各節で同時に上限を達成する。
- **計算量:** 総長L・文字種類Aで $O(L\log(A+1))$ 時間、$O(L)$ 空間。

<a id="text-type-on-duplicate-key-strip-with-free-start"></a>

## 文字が重複する一次元座標列で目標順に読む最小移動距離

キーラベルを一直線に並べた盤と目標ラベル列を与える。開始位置を自由に選べる一本指の打鍵で、移動距離の合計の最小値を求める。

- **API:** `minimum_duplicate_touchbar_distance(keys,target)`。キーの値は任意のint。盤長と目標長はINT_MAX以下。環状ではない。
- **根拠:** 前ラベル各位置の費用に絶対距離を足した最小値が次の費用。左側からは費用から位置を引いた最小、右側からは費用に位置を足した最小を各一回の走査でまとめる。
- **計算量:** 盤長M・目標長N・キー種類A・非同字連打遷移ごとの出現位置走査数Tで $O((M+N)\log(A+1)+T)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordInventoriesAndKeyboardPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(minimal_injective_symbol_numeral("cats").value == 75);
    assert(maximum_grouped_prefix_score({"kiki","kiku","ki"},2)==3);
    assert(minimum_duplicate_touchbar_distance({1,2,1,3},{1,3})==1);
}
~~~
