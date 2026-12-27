---
title: 全行の隣接差を上限以下に保つ最長の列部分列を復元する
documentation_of: ../../daily/algorithm/BoundedColumnVariationChain.hpp
---

整数盤と上限Lに対し、列を順番を保って残し、すべての行で残した隣接2列の値の差がL以下になる最長の選び方を求める。

## API

`bounded_column_variation_chain(a,limit)`。上限は非負。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedColumnVariationChain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{1,-1,1},{2,2,2}}; assert((bounded_column_variation_chain(a,1)==std::vector<int>{0,2}));
}
~~~
{% endraw %}

## 正当性

列iからjへ続けられる条件は二列だけで決まる。jを最後にした最長の長さは条件を満たすi<jの最長値+1であり、直前の列を記録すると最適な部分列が復元できる。

## 計算量・制約

時間 $O(HW^2)$、補助空間 $O(W)$。
