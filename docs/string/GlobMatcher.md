---
title: 任意長のワイルドカードを含むglob照合
documentation_of: ../../daily/string/GlobMatcher.hpp
---

## 問題

固定globパターンとバイト列に対して、列全体がパターンと一致するか、一致する接頭辞の長さは何かを求める。
`?` は1バイト、`*` は空を含む任意長の列に一致する。

## API

- `eez::daily::GlobMatcher(pattern)`：パターンを前処理する。バックスラッシュの直後の1バイトはリテラルとなる。末尾の単独バックスラッシュは `std::invalid_argument`。
- `matches(text)`：全体一致を判定。 `prefix_lengths(text)`：一致する接頭辞の長さを昇順で返す。テキスト全体を消費する照合なので、途中に現れる部分文字列は探索しない。
  空接頭辞も対象。空パターンは空接頭辞だけに一致する。
- バイト単位の比較。特別な文字クラス・ファイルシステム上の区切り・改行除外は定義しない。

~~~cpp
#include "daily/string/GlobMatcher.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::GlobMatcher glob(R"(a*\?b)");
    assert(glob.matches("abc?b"));
    assert((glob.prefix_lengths("a?b?b") == std::vector<std::size_t>{3, 5}));
}
~~~

## 計算量

元のパターン長 $M$、隣接スターをまとめたトークン数 $P$、リテラルの種類数 $D$、
$W=\lfloor P/64\rfloor+1$ とする。構築時間 $O(M+(D+1)W+256)$、格納空間 $O((D+1)W+256)$ ワード。
非空の照会では長さ $N$ に対して時間 $O(NW)$、空の照会では準備だけで $O(W)$、出力を除く追加空間 $O(W)$。
