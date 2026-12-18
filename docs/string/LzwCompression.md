---
title: 辞書上限付きLZWの符号化と復号
documentation_of: ../../daily/string/LzwCompression.hpp
---

## 問題

バイト列と辞書サイズ上限に対して、LZW方式の整数符号列を求める。また、同じ辞書サイズ上限で符号列を復号する。

## API

- `eez::daily::lzw_encode(text,limit=65536)`：初期符号 $0$ から $255$ を符号なしバイト値と対応させ、`uint32_t` の符号列を返す。`limit` は初期256項目も含む上限で、到達後は辞書を固定し、リセットしない。
- `lzw_decode(codes,limit=65536,max_output=SIZE_MAX)`：同じ辞書上限で復号する。先頭符号が初期辞書の外にある場合、以後の辞書参照が不正な場合、または復号バイト数が `max_output` や文字列の長さ上限を超える場合は `nullopt`。
- 辞書上限は両APIとも `uint32_t` で、256未満には `invalid_argument`。空入力は空の符号列または空文字列。
- 出力は整数の列であり、GIFなどで使われるビット列・リセット符号とは形式が異なる。

~~~cpp
#include "daily/string/LzwCompression.hpp"
#include <cassert>
int main() {
    const auto code = eez::daily::lzw_encode("aaaaaa", 260);
    const auto text = eez::daily::lzw_decode(code, 260, 6);
    assert(code.size() == 3 && text && *text == "aaaaaa");
}
~~~

## 計算量

元のバイト数を $N$、最終辞書サイズを $D$、符号数を $K$ とする。符号化はハッシュ表を用いるので期待時間 $O(N)$、正常な非空入力の復号は時間 $O(N+K)$。空入力は定数時間。
作業領域は出力を除いて $O(D)$ で、指定された辞書上限分をあらかじめ確保するわけではない。
