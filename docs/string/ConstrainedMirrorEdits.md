---
title: 部分列出現・鏡映・括弧の制約付き編集
documentation_of: ../../daily/string/ConstrainedMirrorEdits.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="text-max-embeddings-one-insert"></a>

任意パターン用のこのAPIに加え、長さ3専用の[別実装と旧API](WordMorphismsAndCutProfiles.hpp.html#text-one-insert-maximizes-three-letter-embeddings)も利用できます。

## 1文字挿入後の部分列出現数最大化

文字列に1文字を挿入した後の、指定パターンの部分列としての出現数を最大化する。

- **API:** `best_embedding_insertion(p,t,cap=2000000)`。非空パターン。真の最大値が uint64_t を超える場合のみ overflow_error。表が大きければ length_error。
- **根拠:** 新しい出現は挿入文字を使う位置で一意に分割できる。その前後の部分列個数の積を同じ文字について足す。
- **計算量:** 固定バイト文字集合で $O((N+1)M)$ 時間・空間。

<a id="text-allowed-mirror-insert"></a>

## 許可文字だけを挿入して回文化

入力列に対し、許可集合の文字のみを挿入して回文にする最少回数を求める。

- **API:** `allowed_mirror_insertions(p, allowed, cap=2000000)`。バイト列。表サイズ上限超過では length_error。
- **根拠:** 端同士を組にするか、片側の端に挿入文字を対応させる。両側に新規文字を置く最適解は不要。
- **計算量:** $O(N^2+A)$ 時間・$O(N^2)$ 空間。

<a id="text-largest-budget-palindrome"></a>

## 予算内の数字置換で最大の回文

十進数字列と位置置換の予算に対し、作れる辞書順最大の回文を求める。

- **API:** `greatest_budget_palindrome(p,budget)`。長さは固定、先頭0も文字として扱う。
- **根拠:** 左右の不一致に最低1手ずつを確保する。余剰手数で外側から9に上げられるか判定すれば辞書順で最大。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-histogram-palindrome-fill"></a>

## 文字頻度を指定した辞書順最小回文補完

穴付き列と使用後の全ての文字を表す多重集合に対し、辞書順最小の回文補完を求める。

- **API:** `histogram_palindrome_completion(pattern,bag)`。? は穴専用。比較は符号なしバイト順。
- **根拠:** 鏡像位置で確定した組を先に消費し、奇数頻度の文字を中央に確保する。残りの外側の穴に最小の同字組を順に置く。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-locked-dyck-deletion"></a>

## 固定括弧を残す最少削除

3種類の括弧列と削除禁止位置に対し、禁止位置を残して整った括弧列にする最少削除数を求める。

- **API:** `locked_bracket_deletions(p, lock, max_n=280)`。lock は同じ長さの01列で、1は削除禁止。上限超過では length_error。
- **根拠:** 左端を消すか、残すならそれと対応する閉じ括弧を選ぶ。対応の内側と右側は独立。
- **計算量:** $O(N^3)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/string/ConstrainedMirrorEdits.hpp"
#include <cassert>
int main() {
    { auto x=eez::daily::best_embedding_insertion("ab","ab");assert(x.embeddings==2); }
    { auto x=eez::daily::allowed_mirror_insertions("ab","a");assert(x&&x->word=="aba"); }
    { assert(eez::daily::greatest_budget_palindrome("3943",1)=="3993"); }
    { assert(eez::daily::histogram_palindrome_completion("????","baba")=="abba"); }
    { auto x=eez::daily::locked_bracket_deletions("([)]","1010");assert(x&&x->deletions==2); }
}
~~~
