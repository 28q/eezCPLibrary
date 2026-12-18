---
title: 辞書上限付きLZWの符号化と復号
documentation_of: ../../daily/string/LzwCompression.hpp
---

## 問題

バイト列に対してLZW辞書方式で整数符号列を作る。また、符号列と辞書上限に対して元の列を復号する。

## API

- `eez::daily::lzw_encode(text,limit=65536)`：初期符号 $0$ から $255$ を各バイトに対応させる。辞書は `limit` 項目で成長を止める。
- `lzw_decode(codes,limit=65536,max_output=SIZE_MAX)`：同じ辞書上限で復号する。不正な参照や出力上限超過は `nullopt`。辞書上限は $256$ 以上。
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

バイト数 $N$、最終辞書サイズ $D$、符号数 $K$ とする。符号化は期待時間 $O(N+1)$、復号は時間 $O(N+K+1)$。作業空間は出力を除いて $O(D+1)$。
