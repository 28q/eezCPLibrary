---
title: 点代入後の一次・二次・三次累積和をまとめて求める
documentation_of: ../../daily/algorithm/ThirdPrefixPointIndex.hpp
---

整数列の点を代入する。指定した接頭辞の終点で、累積和を一回・二回・三回と繰り返した値を求める。

## API

`eez::daily::ThirdPrefixPointIndex(values); set(i,x); prefix(r)`

半開接頭辞 [0,r) への三つの累積値を法 998244353 で返す。 $0\le r\le N$。空接頭辞は全て 0。入力・更新値は符号付き int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、更新・照会 $O(\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThirdPrefixPointIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ThirdPrefixPointIndex f({1,2,3}); assert(f.prefix(3)[2]==15); f.set(0,0); assert(f.prefix(3)[2]==9);
}
~~~

## 成立する理由

各要素 $a_i$ が三次累積に現れる回数は $(r-i)(r-i+1)/2$。これを $i$ の多項式に展開し、値・一次・二次モーメントの累積和から答える。

**関連問題：** [ABC256F](https://atcoder.jp/contests/abc256/tasks/abc256_f)
