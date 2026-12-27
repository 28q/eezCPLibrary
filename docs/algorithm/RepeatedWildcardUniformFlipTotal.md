---
title: 繰り返すワイルドカード列を単色化する最少反転回数の総和
documentation_of: ../../daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp
---

0・1・? の列を $K$ 回連結する。すべての ? を独立に埋める各方法について、区間ビット反転で全体を単色にする最少手数を求め、その総和を返す。

## API

`eez::daily::repeated_wildcard_uniform_flip_total(pattern,copies)`

繰り返した列を構築せず、全割当での手数和を法 $10^9+7$ で返す。 文字は 0,1,? のみ。空列または 0 回コピーでは 0。別のコピーの ? は独立。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+\log(K+1))$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(repeated_wildcard_uniform_flip_total("?",2)==2);
}
~~~

## 成立する理由

異なる隣接境界が $T$ 本なら、最少反転数は少ない色のラン数で $\lceil T/2\rceil$。従って 2 倍した手数は $T$ と両端が異なる指標の和になる。各対が異なる割当数を、コピー内・境界・両端に分けて合計する。

**関連問題：** [ABC200F](https://atcoder.jp/contests/abc200/tasks/abc200_f)
