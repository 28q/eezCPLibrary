---
title: 符号長から正準接頭辞符号を構築・符号化
documentation_of: ../../daily/string/CanonicalPrefixCode.hpp
---

## 問題

各記号に割り当てる二進符号の長さに対して、同じ長さの記号をID順に割り当てた正準の接頭辞符号を構築する。
記号列とビット列を相互に変換する。

## API

- `eez::daily::CanonicalPrefixCode(lengths)`：記号ID順の符号長列を渡す。長さ0の記号は使わず、正なら $1$～$63$。接頭辞の枠を使い切らない割り当ても許すが、枠を超える場合は例外。
- `code(id)`：符号の整数値と長さ、未割当なら `nullopt`。 `encode(ids)`： `{bytes,bits}` を返す。各バイトでは最上位ビットが先。
- `decode(bytes,bits)`：有効ビットだけを復号する。不足する入力、未割当の枝、途中で切れた符号は `nullopt`。

~~~cpp
#include "daily/string/CanonicalPrefixCode.hpp"
#include <cassert>
#include <vector>
int main() {
    const unsigned lengths[]{1, 2, 2};
    const eez::daily::CanonicalPrefixCode code(lengths);
    const std::size_t ids[]{2, 0, 1};
    const auto bits = code.encode(ids);
    assert(bits.bits == 5 && code.decode(bits.bytes, bits.bits) == (std::vector<std::size_t>{2, 0, 1}));
}
~~~

## 計算量

記号数 $S$、符号長の総和 $L$ に対して構築時間・空間 $O(S+L+64)$。
$B$ 有効ビット、$K$ 記号の符号化・復号は各 $O(B+K+1)$。
