---
title: 二つのサイコロで同じ目が出る確率を最大にする
documentation_of: ../../daily/algorithm/OptimalAgreeingDice.hpp
---

各サイコロの全ての等確率な面にラベルがある。同じラベルが複数の面に現れてよい。二つの異なるサイコロを独立に一度ずつ振る。 一致確率が最大の二個と、その確率を既約分数で求める。

## API

`best_agreeing_dice(dice)` の `i,j` が元添字、`numerator,denominator` が確率。同率は添字対の辞書順最小。2個未満は `nullopt`。各サイコロに1～$2^{31}-1$ 面。ラベルは符号付き32ビット。

~~~cpp
#include "daily/algorithm/OptimalAgreeingDice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {1,1,2},{1,2},{3} }; auto p=best_agreeing_dice(a);
    assert(p && p->i==0 && p->j==1 && p->numerator==1 && p->denominator==2);
}
~~~

## 正当性と計算量

二つの袋で値 $x$ の頻度が $f_x,g_x$ なら一致する面の組は $\sum_x f_xg_x$。面数の積で割れば確率となる。この分数自体は64ビット内だが異なる袋対同士の交差積は超えうるので、既存の `rational_compare` で商と余りを比較し同じ商なら逆数で比較方向を反転する。これで浮動小数や大きな整数に頼らず同率も区別できる。

総面数 $F$、サイコロ数 $N$、最大異種ラベル数 $D$ として時間 $O((F+N^2D)\log(D+2)+N^2\log(F+2))$、空間 $O(F)$。
