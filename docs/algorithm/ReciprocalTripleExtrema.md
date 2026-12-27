---
title: 三要素の和を積で割った有理値の最小・最大を丸めず求める
documentation_of: ../../daily/algorithm/ReciprocalTripleExtrema.hpp
---

非零整数列から異なる三添字を選び、値 $(x+y+z)/(xyz)$ を評価する。 最小・最大の両方を既約分数と実現添字で返す。

## API

`reciprocal_triple_extrema(values)`。要素は $1\le |x_i|\le 10^6$、三個未満は解なし。分数比較・返値は浮動小数不使用。

~~~cpp
#include "daily/algorithm/ReciprocalTripleExtrema.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,2,3}; auto z=reciprocal_triple_extrema(a); assert(z && z->first.numerator==1 && z->first.denominator==1);
}
~~~

## 正当性と計算量

逆数を $u,v,w$ とすれば評価は $uv+vw+wu$ で、他の二個を固定すると残り一個について一次式。全体の逆数順の両端各三個に入らない選択要素は、選択済み二個と異なる端の候補へ値を悪化させず置換できる。六候補内の全組を調べる。分数は整数部分を比べ、等しければ余りの逆数に移る連分数比較で交差積の桁あふれを避ける。

時間 $O(N\log N)$、空間 $O(N)$（入力の値域は固定）。
