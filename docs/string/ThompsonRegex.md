---
title: バックトラックしないバイト正規表現
documentation_of: ../../daily/string/ThompsonRegex.hpp
---

## 問題

バイト列の正規表現と本文が与えられる。本文全体、任意の接頭辞、または任意の連続部分列が受理されるかを求める。

## API

- `ThompsonRegex(pattern)`：連結、選択 `|`、括弧、直前の要素の反復 `*`（0回以上）、`+`（1回以上）、`?`（0回または1回）を扱う。優先順位は反復、連結、選択の順。
- `.` は改行やNULを含む任意の1バイト。入力・パターンとも `string_view` で受け取り、Unicodeの文字単位には分割しない。バックスラッシュは直後のバイトを文字どおり扱う。空式や空の選択肢は空列に一致する。
- ほかのバイトはリテラル。たとえば `[ab]`、`^a$` は文字クラス・アンカーとして解釈しない。後方参照・キャプチャも提供しない。対応しない括弧、末尾の単独バックスラッシュ、連続した反復記号などは `std::invalid_argument`。
- `full_match(text)`：全体一致。`contains_match(text)`：空を含む連続部分列への一致の有無。`prefix_lengths(text)`：一致する接頭辞のバイト長を昇順で返す。空式を受理する場合は0も含む（`contains_match` は本文を消費する前に真）。

~~~cpp
#include "daily/string/ThompsonRegex.hpp"
#include <cassert>
int main() {
    const eez::daily::ThompsonRegex re("(ab|c)+d?");
    assert(re.full_match("abcabd") && !re.full_match("xxab"));
    assert(re.contains_match("xxab") && re.prefix_lengths("abcx").size()==2);
}
~~~

## 計算量

パターン長 $P$ に対し、構築時間・領域は $O(P)$（空式は定数時間・領域）。本文長 $N$ の照会は、本文・式がともに非空なら時間 $O(NP)$。片方だけが空なら高々長い側に対して線形、両方空なら定数時間。出力を除く追加領域は $O(P)$（空式では定数）。

Thompson 構成で空遷移付き非決定性有限オートマトンに変換する。各入力位置で到達可能な状態をまとめて更新し、選択肢をバックトラックで個別に探索しない。
