---
title: 対称行列の慣性と二次形式の向き
documentation_of: ../../daily/linear-algebra/SymmetricInertia.hpp
---

## 問題

順序体上の対称行列 \(A\) が与えられる。合同対角化したときの正・負・零の項数と、それぞれの方向を求める。

## API

`symmetric_inertia(A)`

型は厳密な順序体を想定。自動的な数値許容値は設けない。浮動小数点でのほぼ零の判定には向かない。
`positive`、`negative`、`zero` は正・負・零の項数。`positive_direction` と `negative_direction` は二次形式の符号を証明する向き。
`kernel_direction` は零空間の非零ベクトルを返す。該当する向きがなければ空列。固有値自体は求めない。

## 計算量

時間 \(O(n^3)\)、領域 \(O(n^2)\)。

## 使用例

~~~cpp
#include "daily/linear-algebra/SymmetricInertia.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto r=eez::daily::symmetric_inertia<long double>({ {0,1},{1,0} });
    assert(r.positive==1 && r.negative==1 && r.zero==0);
}
~~~
