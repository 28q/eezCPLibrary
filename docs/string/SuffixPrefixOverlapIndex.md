---
title: 辞書の各語との最長接尾辞・接頭辞重なり
documentation_of: ../../daily/string/SuffixPrefixOverlapIndex.hpp
---

## 問題

辞書の語列 $W$ と始点の語 $S$ に対して、$S$ の接尾辞と $W_i$ の接頭辞が一致する最長の長さを、全 $i$ について求める。
空文字列も一致とみなす。

## API

- `eez::daily::SuffixPrefixOverlapIndex(words)`：`span<const string_view>` の辞書を渡す。各文字を1バイトとして扱う。辞書文字列の参照は保持しないので、構築後に元の文字列を破棄できる。
- `overlaps(source_id)`：辞書の入力順の0始まりの番号を指定し、全辞書語への重なり長を入力順で返す。番号が範囲外なら `out_of_range`。
- `overlaps(source)`：任意の `string_view` を始点として同じ結果を返す。
- `size()`：重複語・空語も含む辞書の語数を返す。
- 自分自身や重複語も別の出力位置を持つ。完全一致の重なりも許す。辞書語数が `INT32_MAX` 以上の場合は `length_error`。

~~~cpp
#include "daily/string/SuffixPrefixOverlapIndex.hpp"
#include <cassert>
#include <string_view>
#include <vector>
int main() {
    const std::string_view words[]{"ababa", "aba", "baa", "x"};
    const eez::daily::SuffixPrefixOverlapIndex index(words);
    assert((index.overlaps(std::size_t(0)) == std::vector<std::size_t>{5, 3, 2, 0}));
    assert((index.overlaps("zzab") == std::vector<std::size_t>{2, 2, 1, 0}));
}
~~~

## 計算量

Aho–Corasick の失敗リンクをたどり、接尾辞になっている辞書内の接頭辞を長い順に列挙する。
各接頭辞を持つ辞書語はトライの部分木にまとまるため、Union-Find でまだ結果を得ていない語だけを走査する。

辞書語数 $D$、総バイト長 $L$ に対して、固定のバイトアルファベットでは構築時間・領域 $O(L+D)$。空辞書の構築は定数時間。
失敗リンク列の長さを $F$ として、辞書IDの照会は時間 $O((D+F)\alpha(D+1))$、追加領域 $O(D)$（$D>0$）。
任意の語 $S$ を渡す場合は、さらに走査時間 $O(|S|)$。空辞書でも任意の語を渡すと走査するが、結果は空配列になる。
