---
title: 注文数だけ同じ大きさの品片を取り出す最小切断回数を求める
documentation_of: ../../daily/algorithm/EqualServingPieceCuts.hpp
---

品の大きさは正整数、一本の切断で一つの品片を任意の正の大きさ二つに分ける。作る共通の一人前の大きさは自由で、余りは捨ててよい。 指定人数への同量提供に必要な最少切断回数と共通量の既約分数を返す。

## API

`equal_serving_piece_cuts(sizes,d)`。サイズは正で $10^{15}$ 以下の64ビット、注文数1..100。元品がないときは解なし。

~~~cpp
#include "daily/algorithm/EqualServingPieceCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{3,6}; auto z=equal_serving_piece_cuts(a,3); assert(z && z->cuts==1 && z->numerator==3 && z->denominator==1);
}
~~~

## 正当性と計算量

一人前 $s$ を決め、ある品をちょうど使い切って $q$ 人分取ると切断は $q-1$、余りがあると $q$ 回。一品を $D$ 等分すれば $D-1$ 以下なので、最適解では少なくとも一品を使い切り、$s=a_i/j$ の候補だけで足りる。全容量が $D$ に届く候補について、使い切る個数を最大にするには、必要人数の小さい完割品から選ぶ。残枠は任意の部分使用で満たせる。各候補の完割個数は候補生成時に記録し、全容量が足りるかは大きい方から高々 $D$ 品を見れば十分。

品数 $N$、注文数 $D$ として時間 $O(ND(\log(ND+2)+D))$、空間 $O(ND)$。
