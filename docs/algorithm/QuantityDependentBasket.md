---
title: 購入個数に応じて品ごとに異なる上乗せがある市場で最多品数と最小代金を求める
documentation_of: ../../daily/algorithm/QuantityDependentBasket.hpp
---

各品は一つまで買え、$k$ 品買うと品 $i$ の価格は $a_i+k b_i$ になる。基礎額と上乗せ係数は非負。予算を超えない。 買える最大品数、その品数での最小代金、選んだ添字を返す。

## API

`quantity_dependent_basket(items,budget)`。両価格属性は32ビット非負、件数100万以下。費用の加算は予算残額と比較してオーバーフローを回避。

~~~cpp
#include "daily/algorithm/QuantityDependentBasket.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,1},{1,4},{3,1} }; auto z=quantity_dependent_basket(a,10); assert(z.cost==9 && z.items.size()==2);
}
~~~

## 正当性と計算量

個数を固定するとその個数での価格が安い順の購入が最適。上乗せ係数は非負なので実現可能な個数は0からの接頭辞になる。個数を二分探索し、最後の価格順から購入する品を返す。

時間 $O(N\log^2 N)$、空間 $O(N)$。
