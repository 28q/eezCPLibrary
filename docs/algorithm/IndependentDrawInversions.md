---
title: 独立な一様抽選値を並べたときの期待転倒数を小数六桁に正確に丸める
documentation_of: ../../daily/algorithm/IndependentDrawInversions.hpp
---

位置 $i$ の整数は $1,\ldots,R_i$ から独立一様に一個選ぶ。転倒は $i<j$ かつ左の値が右より大きい場合だけを数える。 期待転倒数を最近接・同距離偶数丸めした百万分率で返す。

## API

`independent_draw_inversion_millionths(r)`。$1\le R_i\le100$、列長1000以下。返値が1057143なら期待転倒数の6桁表示は1.057143。

~~~cpp
#include "daily/algorithm/IndependentDrawInversions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{5,2,7}; assert(independent_draw_inversion_millionths(a)==1057143);
}
~~~

## 正当性と計算量

左上限 $a$、右上限 $b$ の一対の確率は $a\le b$ なら $(a-1)/(2b)$、それ以外は $(2a-b-1)/(2a)$。前に出た上限の度数を使い、同じ分母の分子をまとめる。最後に多倍長整数の有理数として足し、百万倍の商と余りを比較して同距離を偶数に丸める。

上限値 $V\le100$ に対し集計 $O(NV)$。最後の有理数は $O(V\log V+\log(N+2))$ ビット、$O(V+\log(N+2))$ 回の小整数乗算・加減算・比較。
