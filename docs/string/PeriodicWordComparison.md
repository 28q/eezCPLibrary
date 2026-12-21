---
title: 反復で表した2列の厳密な辞書順比較
documentation_of: ../../daily/string/PeriodicWordComparison.hpp
---

## 問題

それぞれ別のバイト列を指定回数だけ繰り返して得た2つの列に対して、展開せずに共通接頭辞長と辞書順を求める。

## API

- `eez::daily::compare_periodic_words(a,copies_a,b,copies_b)`： `{lcp,order}` を返す。比較値 `order` は、第1列が第2列より小さい・等しい・大きいとき、それぞれ $-1,0,1$。バイトは符号なしとして比較し、一方が接頭辞なら短い方が先。
- 反復回数0や空ブロックは空列を表す。反復回数は符号なし64ビット。どちらかの展開長が同型に収まらない場合、相手が空でも `std::length_error`。ハッシュは使わない。

~~~cpp
#include "daily/string/PeriodicWordComparison.hpp"
#include <cassert>
int main() {
    const auto r = eez::daily::compare_periodic_words("ab", 1000000000, "abab", 500000000);
    assert(r.lcp == 2000000000 && r.order == 0);
}
~~~

## 計算量

ブロック長 $P,Q$、短い方の展開長 $L$ に対して時間 $O(\log(\min(P,Q)+1)+\min(L,P+Q-\gcd(P,Q)))$、追加空間 $O(1)$。一方の展開が空なら定数時間。
Fine–Wilf の定理から、十分長い一致が続けば以降の反復も等しい。
