---
title: 部分文字列を含む文書数の照会
documentation_of: ../../daily/string/SubstringDocumentFrequency.hpp
---

## 問題

固定された複数のバイト列に対して、パターンを連続部分列として含む入力の本数と、すべての入力での出現回数の合計を求める。

## API

- `SubstringDocumentFrequency(documents)`：`string_view` の列を前処理する。同じ内容でも入力位置が違えば別の文書。元の文書への参照は保持しない。
- `query(pattern)`：`documents` に文書数、`occurrences` に出現回数を返す。出現の重なりも数え、文書の境界をまたぐ一致は数えない。どちらの個数も `size_t`。パターンが最長の文書よりも長ければ探索せず両方0を返す。
- 空パターンは空文書を含むすべての文書に現れ、各文書の長さに1を足した分だけ出現する。任意のバイト値を扱う。

~~~cpp
#include "daily/string/SubstringDocumentFrequency.hpp"
#include <cassert>
int main() {
    const std::string_view s[] = {"banana","banana","ananas",""};
    const eez::daily::SubstringDocumentFrequency index(s);
    const auto r=index.query("ana");
    assert(r.documents==3 && r.occurrences==6);
}
~~~

## 計算量

総文書長に文書数を足したものを $N$（`INT_MAX` 以上なら `std::length_error`）、パターン長を $P$ とする。
構築時間・領域ともに $O(N\log N)$、照会 $O((P+1)\log N)$。空パターンと、最長の文書より長いパターンの照会は $O(1)$。

一致する接尾辞は接尾辞配列上の連続区間になる。区間内で同じ文書を1回だけ数えるため、その文書の直前の出現が区間の左端より前にある接尾辞の数を求める。
