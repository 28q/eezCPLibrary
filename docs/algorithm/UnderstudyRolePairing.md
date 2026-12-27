---
title: 各役の二人が同時に欠けるのを避け、公演成立の確率を最大化する
documentation_of: ../../daily/algorithm/UnderstudyRolePairing.hpp
---

偶数人が独立に指定確率で欠席する。全員を二人一組にして、すべての組で少なくとも一人が出席したときに公演が成立する。 最大成立確率、その自然対数、最適ペアの元添字を返す。

## API

`understudy_role_pairing(absence)`。欠席確率は有限の $[0,1]$、人数は偶数。確率が極小のときは `log_probability` を使う。空集合は成立確率1。

~~~cpp
#include "daily/algorithm/UnderstudyRolePairing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<long double> a{0,0,1,1}; auto z=understudy_role_pairing(a); assert(z.probability==1 && z.pairs.size()==2);
}
~~~

## 正当性と計算量

欠席確率 $a\le b\le c\le d$ を取る。両端を組ませた $(1-ad)(1-bc)$ は $(1-ab)(1-cd)$ より $(c-a)(d-b)$、$(1-ac)(1-bd)$ より $(b-a)(d-c)$ だけ大きい。最小と最大を同じ組にする交換を繰り返してよい。

人数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
