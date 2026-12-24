---
title: 反復記法・ワイルドカードと発話列の固定操作
documentation_of: ../../daily/string/WordPrograms.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="text-nested-repeat-encoding"></a>

## 反復ブロックで最短に符号化

英小文字列に対し、文字の連結とブロック反復で最短の表記を求める。

- **API:** `shortest_repeat_encoding(p, max_n=160)`。反復は `k[式]`（十進整数 $k\ge2$）。上限超過は length_error。
- **根拠:** 最外部は文字、連結の分割、または区間全体の周期のいずれか。全候補を区間 DP で比較する。
- **計算量:** 文字列コピー込み $O(N^4)$ 時間、$O(N^3)$ 空間。

<a id="text-copied-tape-index"></a>

## テープ全体の反復後の文字

文字を追記する命令とテープ全体を複製する命令に対し、展開後の指定位置の文字を求める。

- **API:** `copied_tape_byte(commands, k)`。英小文字は追記、2〜9は空でないテープをその倍数にする。位置は1始まりの uint64_t。
- **根拠:** 長さが $k$ に達するまで記録し、反復を逆にたどるたび元のコピー内の位置に戻す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-shortest-common-glob"></a>

## グロブ2個の最短共通展開

指定した文字集合と2個のワイルドカードパターンに対し、両方に一致する最短の文字列を求める。

- **API:** `shortest_common_glob_word(p,q,alphabet,cap=2000000)`。? は1文字、* は任意長。両パターンの位置対数が cap を超えると length_error。
- **根拠:** 星の終了をコスト0、両側で同時に1文字を読む遷移をコスト1として最短路を復元する。
- **計算量:** $O((N+1)(M+1)+A)$ 時間・空間、$A$ は入力アルファベットの長さ。

<a id="text-interleaved-actor-word"></a>

## 固定語を並行して発する最小人数

相異なる文字からなる語と発話ログに対し、各人がその語を繰り返してログを作る最少人数を求める。

- **API:** `word_actor_schedule(stream,word)`。全員が単語境界で終了する。空語・重複文字の語は invalid_argument。
- **根拠:** 文字は進行段階を一意に決める。開始時に休止中の人を優先すれば、必要人数は同時進行数の最大になる。
- **計算量:** 語長を $L$ として $O(N+L)$ 時間・空間。

<a id="text-insert-for-universality"></a>

## 全長k語を部分列として含める挿入

有限アルファベット上の列に対し、長さ k の全語を部分列として含むようにする最少挿入を求める。

- **API:** `insert_for_subsequence_universality(p, alphabet, k, work_cap=10000000)`。重複のない alphabet のみ。超過時は length_error。
- **根拠:** 左から各文字を全て含む最短区間を切ると、その区間数が保証可能な長さになる。次に各区間を閉じる文字を取る反例が上界を与える。元列の空を許す $k$ 分割の各区間で不足文字を挿入すればよい。
- **計算量:** $O(K(N+1)^2+KA)$ 時間、出力以外 $O(K(N+1))$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordPrograms.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::shortest_repeat_encoding("aaaaaaaaa")=="9[a]"); }
    { assert(eez::daily::copied_tape_byte("leet2code3",10)=='o'); }
    { assert(eez::daily::shortest_common_glob_word("a*b","?b","ab")=="ab"); }
    { auto x=eez::daily::word_actor_schedule("ccrrooaakk","croak");assert(x&&x->actors==2); }
    { auto x=eez::daily::insert_for_subsequence_universality("abba","ab",2);assert(x.insertions==0); }
}
~~~
