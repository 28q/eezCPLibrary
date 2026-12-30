---
title: 指定パターンの配置・出現破壊・正則括弧列補完
documentation_of: ../../daily/string/PlacedPatternsAndDyckChoices.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-enforce-literal-placement-list"></a>

## 指定位置に辞書文字列を出現させる辞書順最小文字列

長さと英小文字辞書および配置指定に対し、全ての指定開始位置に指定語が現れる辞書順最小の語を求める。

- **API:** `least_word_with_placed_patterns(n,words,places)`。重複位置・空の指定語可。範囲違反は out_of_range。
- **根拠:** 指定を開始点順に見て未記入の部分だけを描き、残りを a にする。食い違いは Aho–Corasick の失敗木で検出する。各指定の末尾における状態が対応する終了ノードの子孫であることが、指定語一致の必要十分条件。
- **計算量:** 配置数 $K$、辞書総長 $T$、語数 $D$ に対し $O(N+K\log K+26T+D)$ 時間、$O(N+K+26T+D)$ 空間。

<a id="text-dyck-word-with-marked-literal-block"></a>

## 固定の括弧部分語を指定位置に含む正しい列を数える

長さと固定の括弧列に対し、その括弧列を各開始位置に置いたときに前後を補って作れる正しい括弧列の個数を求める。

- **API:** `balanced_word_placements_by_start(n,block,mod,cell_cap)`。空ブロック可。ブロックが長過ぎれば空配列。一つの完成語が複数位置を満たせば位置ごとに数える。
- **根拠:** 前半の長さと未閉括弧数の歩道数を表にする。ブロックの途中で高さが負にならない始点に限り、高さの変化を足して後半の必要開始高を求める。後半の逆向きかつ括弧反転した歩道数との積を足す。
- **計算量:** 自由位置数 $F=N-\lvert P\rvert$、固定語長 $P$ として $O(F^2+\lvert P\rvert)$ 時間、$O(F^2)$ 空間。

<a id="text-suffix-dictionary-unequal-two-three"></a>

## 長さ2・3の相異なる隣接片で読める接尾辞の語彙を列挙する

語と保留する先頭長に対し、それ以降から始まる接尾辞を長さ2または3の片に切り隣接片を異ならせたとき、使える全ての異なる片を求める。

- **API:** `possible_unequal_suffix_chunks(s,skip)`。保留長の既定値は5。どの表現でも切れない片は返さない。
- **根拠:** 右から各位置の2通りの先頭片長について、その後ろに異なる有効片を置けるかを調べる。許可範囲内の全開始点を走査するため、途中のどの片も自身を先頭片として列挙できる。
- **計算量:** 異なる出力片数 $D$ に対して $O(N\log(D+2))$ 時間、$O(N+D)$ 空間。

<a id="text-extend-tail-for-largest-tandem"></a>

## 末尾への文字挿入でタンデム反復を含む最大長部分文字列

語と追加文字数に対し、その数の任意文字を末尾に加えた後で、同じ語を2回続けた部分文字列の長さを最大化する。

- **API:** `max_tandem_after_appending(s,k)`。同じ長さなら最も左の候補。正の長さがなければ半長0。
- **根拠:** 片側長 $h$ ごとに距離 $h$ の対を走査する。右が新しい位置なら必ず整合でき、そうでなければ両字が一致する必要がある。整合した対が $h$ 個連続することと二乗語の構成可能性は同値。
- **計算量:** 総長 $L=N+k$ に対し最悪 $O(L^2)$ 時間、$O(1)$ 空間。$\lfloor L/2\rfloor\ge N$ なら $O(1)$。

<a id="text-max-prefixes-selected-from-lexical-interval"></a>

## 辞書順区間から語を選んで異なる接頭辞数を最大化する

等長の二進語の辞書順区間と個数上限に対し、区間内から上限個までの語を選んだときの異なる非空接頭辞数の最大値を求める。

- **API:** `maximum_prefix_diversity_in_binary_interval(lo,hi,k)`。全て同じ長さ、0と1で表記する。64ビットに答えが収まらなければ overflow_error。
- **根拠:** 深さごとの可能な接頭辞は二進数として連続区間になる。個数が $k$ に達する直前までは全親を選び、初めて達した深さで全親を覆う異なる $k$ 子を選んでから各々延長すれば、各深さで可能個数と $k$ の小さい方に同時に達する。個数は $k$ で飽和させて更新する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-erase-pattern-occurrences-independently"></a>

## 非交差なパターン出現選択で全出現に交差する最小選択数

語と非空パターンに対し、まだ壊れていない出現を一つ選んでその区間を全て印に変え、全出現を壊す最少選択数と最適な位置集合数を求める。

- **API:** `erase_all_occurrences_by_disjoint_marks(s,p,mod)`。印はどのパターン文字とも一致しない。選択順だけが異なる場合は同じ集合。
- **根拠:** 最左の未処理出現と交わる出現を一つ選ぶ。次の未処理位置は、選んだ区間の右端以上で最初の開始点。各最適位置集合を左から一度だけ数えるこの遷移の最小値と同点の和を範囲集計する。
- **計算量:** 出現数 $K$、パターン長 $P$ に対し $O(N+P+K\log K)$ 時間、$O(P+K)$ 空間。

<a id="text-certify-bracket-completion-multiplicity"></a>

## 正則括弧列補完の不可能・一意・複数判定と構成

開括弧・閉括弧・穴からなる語に対し、正しい括弧列への補完を0・1・2通り以上に分類する。

- **API:** `distinguish_balanced_wildcard_completions(s)`。空語は1通り。2例目以降の総数は求めない。
- **根拠:** 最初の穴から必要数を開きにすれば全位置で残高が最大の候補になる。別解はその開きの一つを後ろの閉じと交換する。最も遅い穴の開きと最も早い穴の閉じの交換が残高を最小範囲でしか下げず、これが無効ならどの別解も存在しない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-maximize-after-one-digit-pair-sum"></a>

## 隣接する十進2桁を和で置換して最大表記を作る

長さ2以上の十進列に対し、隣り合う2桁をその和の十進表記にちょうど一度置き換えた結果のうち、長さ優先・同長なら辞書順で最大のものを求める。

- **API:** `maximum_after_one_decimal_neighbor_sum(s)`。先頭0なしなら長さ優先順は通常の整数順と同じ。
- **根拠:** 繰上がる位置なら長さを維持でき、そこで生じる先頭1は元の桁以下なので右端を優先する（元も1なら続く桁が下がる）。繰上がりがない場合は左端で足すと最初の桁を最大限早く増やせる。
- **計算量:** $O(N)$ 時間、出力を除き $O(1)$ 空間。

<a id="text-least-mirrored-prefix-word"></a>

## 接頭辞とその逆順を連結した最小語を選ぶ

非空語に対し、一つの非空接頭辞とその反転を連結して得る辞書順最小の語を求める。

- **API:** `least_prefix_and_its_mirror(s)`。符号なしバイト順。
- **根拠:** 2字目が先頭以上なら長さ1の接頭辞が最適。小さければ減少開始後の非増加区間を延長する。この範囲では折返しより小さい字を先に出せ、等字が続くときも、折り返せばやがて前のより大きい字が先に出る。最初の上昇を含めると折返した方が小さい。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-parallel-erase-before-special-letter"></a>

## 特殊文字の直前を同時消去して停止までの回数を求める

語と特殊文字に対し、各ラウンドで全ての特殊文字の直前の現存文字を同時に消すとき、変化が終わるまでのラウンド数と残る語を求める。

- **API:** `parallel_erase_before_special(s,special)`。特殊文字も消去対象。操作できない最終ラウンドは数えない。
- **根拠:** 初めの特殊文字の前の文字群と、隣接する特殊文字間の区間（左の特殊文字を含む）は、それぞれ毎回右端から1字失う。右側の特殊文字が消えても、その消去元の特殊文字に役割が引き継がれる。最大の区間長が答えで、最後の特殊文字以後は残る。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/PlacedPatternsAndDyckChoices.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<RequiredWordPlacement> places{ {0,0}, {1,1} };
    assert(least_word_with_placed_patterns(4,{"ab","bc"},places)=="abca");
    assert(balanced_word_placements_by_start(4,"()")[0]==1);
    assert(possible_unequal_suffix_chunks("abcab",0).size()>0);
    assert(max_tandem_after_appending("abc",3).half==3);
    assert(maximum_prefix_diversity_in_binary_interval("00","11",2)==4);
    assert(erase_all_occurrences_by_disjoint_marks("aaaa","aa").minimum==1);
    assert(distinguish_balanced_wildcard_completions("????").second);
    assert(maximum_after_one_decimal_neighbor_sum("1499")=="1418");
    assert(least_prefix_and_its_mirror("cba")=="cbaabc");
    assert(parallel_erase_before_special("xxaxxa",'a').rounds==3);
}
~~~
