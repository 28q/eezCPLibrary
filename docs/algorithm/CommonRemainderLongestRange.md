---
title: 共通の法で全要素の余りが揃う最長区間
documentation_of: ../../daily/algorithm/CommonRemainderLongestRange.hpp
---

整数列から連続区間と整数 $m\ge2$ を選び、区間の全要素の $m$ による余りを揃える。条件を満たす最長区間を求める。

## API

`eez::daily::common_remainder_longest_range(a)`

最長の半開区間と実際に使える法。空列では空区間と法 2。 負値と同値に対応し、同じ長さなら最左の区間を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(V+2))$ 回の GCD、$O(\log(V+2))$ 空間。$V$ は隣接差の絶対値の最大。

## 使用例

~~~cpp
#include "daily/algorithm/CommonRemainderLongestRange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=common_remainder_longest_range({2,6,10,13}); assert(q.l==0 && q.r==3 && q.modulus==4);
}
~~~

## 成立する理由

ある法で余りが揃うことは、その法が全隣接差を割ることと同値。差の GCD が 1 でない接尾区間を調べる。異なる正の GCD は真の約数に変わるたび半分以下になる。

**関連問題：** [CF1548B](https://codeforces.com/contest/1548/problem/B)
