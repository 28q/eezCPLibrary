---
title: 文字頻度・辞書接頭辞・文字列照合
documentation_of: ../../daily/string/WordSupplyAndMatching.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-terminator-suffix-reference"></a>

## 接尾辞共有による区切り文字付き辞書文字列の最小格納長

文字列群と終端文字が与えられる。連結列の指定位置から次の終端文字まで読むと各入力文字列を復元できるようにする。最短連結列と各開始位置を求める。

- **API:** `minimum_suffix_word_tape(words,delim='#')`。終端文字を語に含めない。重複・空語可。
- **根拠:** 他の語の接尾辞でない各極大語は別々の終端を必要とし、各極大語と終端を1回ずつ書けば全語を収容できる。逆向き辞書順で走査すれば、接尾辞となる語には直前の語の開始点からのずれを割り当てられる。
- **計算量:** 語数 $M$・最大長 $L$・総長 $T$ で $O(T+M(L+1)\log(M+2))$ 時間、出力以外 $O(M)$ 空間。

<a id="text-ordered-palindrome-word-pairs"></a>

## 文字列を順に連結すると回文となる相異なる添字対の列挙

語列に対し、指定順に連結すると回文になる相異なる添字の順序対を全て求める。

- **API:** `palindromic_ordered_join_pairs(words)`。同じ内容の別添字、空語を許す。
- **根拠:** 長い方の余る部分が回文で、残りが短い語の逆順なら十分かつ必要。各語の全切れ目を回文半径と逆順辞書照合で検査する。等長対は一方の走査方向だけで受理。
- **計算量:** 総長 $T$・語数 $M$・最大長 $L$・出力数 $R$ で $O((T+M)(L+1)\log(M+2)+R)$ 時間、$O(T+M+R)$ 空間。

<a id="text-shortest-dictionary-root"></a>

## 単語を最短の辞書語根に置き換える

語根辞書と単語に対し、接頭辞になっている最短の語根があれば単語をその語根に置換する。

- **API:** `DictionaryRootShortener(roots).shorten(word)`。語根は非空、照会語は空でもよい。
- **根拠:** トライを先頭から順に降り、最初に終端へ達した時点が最短の語根である。終端前に辺が途切れたら置換しない。
- **計算量:** バイト文字集合で構築 $O(T)$・照会 $O(N)$ 時間、索引 $O(T)$ 空間。

<a id="text-all-prefixes-in-dictionary"></a>

## すべての非空接頭辞が辞書にある最長文字列

辞書に対し、空語から1文字ずつ末尾に付け、各段階で辞書に含まれる語だけを経由して作れる最長の非空語を求める。

- **API:** `longest_prefix_buildable_word(words)`。空語を開始点とし、空の辞書項目は答えにしない。
- **根拠:** 長さ昇順に処理する。末字を除いた唯一の親が構築可能なときに限りその語も構築可能。等長語を辞書順で見ると最初の語が同率最小。
- **計算量:** 語数 $M$・最大長 $L$ で $O(M(L+1)\log(M+2))$ 時間、総長 $T$ として $O(T+M)$ 空間。

<a id="text-run-limited-greatest-subbag"></a>

## 各文字の個数上限と同字連続長上限付き辞書順最大文字列

各文字の使用可能個数と同じ文字の連続長上限が与えられる。上限を満たす文字列の辞書順最大値を求める（余る文字は使わなくてよい）。

- **API:** `lexicographic_run_limited_supply(s,k)`。$k=0$ は空語。在庫を使い切る必要はない。
- **根拠:** 現時点で使える最大文字を上限まで置く。まだ同じ文字が残れば、一つ下の使用可能な最大文字を1つだけ挟めば最大文字を再開できる。区切りがなければ終了してよい。
- **計算量:** $O(N+256)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-rank-separated-neighbor-substitutions"></a>

## 隣り合う英字の順位差を2以上にする最少置換

英小文字列に対し、隣り合う文字のアルファベット順位差がどこでも2以上になるようにする最少1文字置換と結果を求める。

- **API:** `separate_almost_equal_neighbors(s)`。英小文字のみ。バイト位置は保存する。
- **根拠:** 左から最初の違反辺の右端を修正し、左右どちらとも順位が近くない文字にする。避けるのは高々6文字。処理した違反辺は元の列で端点を共有せず、それぞれ少なくとも1回の置換が必要なので最少。
- **計算量:** $O(N)$ 時間、結果以外 $O(1)$ 空間。

<a id="text-flexible-source-match-intervals"></a>

## 高々 K 文字種の自由置換による一致連続区間数の最大化

等長二文字列と整数 K に対し、元列の高々 K 種類の文字を選び、それらの各出現を独立に置換できる。置換後に対応するすべての位置が一致する連続区間数を最大化する。

- **API:** `maximize_flexible_match_intervals(a,b,k,symbol_cap=20)`。不一致位置の文字種数 $V$ が予算内なら全て採用。超えるときは $V\le\min(31,\mathrm{symbol\_cap})$ が必要。長さは32ビット以内。
- **根拠:** 選んだ文字種では全て目標文字に合わせるのが最適で、元々一致するか選択された位置の連続長を足し込めば一致区間数になる。不一致に使われる文字種だけを部分集合列挙する。
- **計算量:** 全部選べる場合 $O(N)$、通常 $O(2^V+N\binom{V}{K})$ 時間、出力以外 $O(256)$ 空間。

<a id="text-unlisted-underscore-join"></a>

## 禁止一覧にない下線連結の名前を構成

非空成分語の列、禁止名集合、長さ範囲に対し、全成分を一度ずつ好きな順に並べ間に1個以上の下線を入れた未登録名を1つ求める。

- **API:** `unlisted_joined_username(parts,forbidden,lower=3,upper=16)`。英小文字成分1〜9個。上限長は32以下。空の成分列は nullopt。
- **根拠:** 相異なる成分順列を順に試す。必要な下線を1個ずつ確保し、残りの長さを各隙間へ全通り配分する。各完成候補で下限長と禁止集合だけを検査すればよい。
- **計算量:** 上限長 $U$、成分数 $M$、禁止数 $F$ で保守的に $O(M!\,M(U+1)^M\log(F+2))$ 時間、出力と入力以外 $O(MU)$ 空間。

<a id="text-odd-mirror-span-product"></a>

## 重ならない二つの奇数長回文の長さの積を最大化

文字列に対し、重ならない非空の奇数長回文区間を二つ選ぶとき、その長さの積の最大値を求める。

- **API:** `max_product_two_odd_palindromes(s)`。奇数長だけを対象。長さは32ビット以内。
- **根拠:** Manacherの各最大半径から左右端に最大奇数回文長を置く。端を1つ内へ移すと長さ2減の回文があり、全中心を覆える。接頭・接尾の最長値を累積し、二つを分離する切れ目ごとに積を試す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-expiring-position-equality"></a>

## 期限付き比較位置除外・文字交換・二文字列一致クエリ

等長の二文字列を保持する。指定位置を期限付きで両列の比較から除く操作、任意の二セルを交換する操作、除外位置を無視した二列一致照会を時刻順に処理する。

- **API:** `TimedBlockedWordComparison(a,b); block(t,p,duration); exchange(t,row1,p,row2,q); equal(t)`。行番号は0/1、時刻非減少、非表示は半開区間。重複指定では期限の長い方を残す。
- **根拠:** 表示中の不一致数を持つ。交換は関係する高々2位置の寄与だけを更新する。最小ヒープから期限切れを復帰させ、古い期限のイベントは現期限との照合で無視する。
- **計算量:** 構築 $O(N)$、$Q$ 操作で合計 $O(Q\log(Q+2))$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSupplyAndMatching.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto tape=minimum_suffix_word_tape({"time","me","bell"}); assert(tape.tape.size()==10);
    assert(palindromic_ordered_join_pairs({"ab","ba","z"}).size()==2);
    assert(DictionaryRootShortener({"cat","cattle"}).shorten("cattle")=="cat");
    assert(longest_prefix_buildable_word({"w","wo","wor","word","work"})=="word");
    assert(lexicographic_run_limited_supply("cczazcc",3)=="zzcccac");
    assert(separate_almost_equal_neighbors("aaaaa").edits==2);
    assert(maximize_flexible_match_intervals("aac","bbc",1).intervals==6);
    assert(unlisted_joined_username({"ab","cd"},{},5,5)=="ab_cd");
    assert(max_product_two_odd_palindromes("ababbb")==9);
    TimedBlockedWordComparison q("ab","ac"); q.block(0,1,2);
    assert(q.equal(1) && !q.equal(2));
}
~~~
