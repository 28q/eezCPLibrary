---
title: 分子が分母以上となる袋内の二値を選び、余りを最大化する
documentation_of: ../../daily/algorithm/MaximumLargerNumeratorRemainder.hpp
---

明示された正整数の袋から分子・分母を選ぶ。同じ要素を二度用いてよいが、分子は分母以上でなければならない。 整数除算の余りの最大値と、それを達成する分子・分母を返す。空なら解なし。

## API

`maximum_larger_numerator_remainder(values)`。値は1〜100万。個数ではなく値域を使う。

~~~cpp
#include "daily/algorithm/MaximumLargerNumeratorRemainder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> a{3,4,5}; auto z=maximum_larger_numerator_remainder(a); assert(z && z->remainder==2);
}
~~~

## 正当性と計算量

各分母 $d$ について、商が $q$ の帯 $[qd,(q+1)d)$ では分子が大きいほど余りが大きい。各帯上端の直前に存在する最大値を前処理で引く。異なる分母全体の帯数は調和和で抑えられる。

最大入力値 $V$ として時間 $O(N+V\log(V+1))$、空間 $O(V)$。
