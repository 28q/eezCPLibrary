---
title: 順に来る客に、希望ラベルを持つ未販売品のうち最安を割り当てる
documentation_of: ../../daily/algorithm/CheapestTaggedStockDispatch.hpp
---

各品は価格と複数のラベルを持つ。各客は希望ラベル一つを指定し、それを持つ最安品を購入する。価格同点は元の品番号が小さい方を選ぶ。 客ごとに売れた品の番号を返す。在庫がないときは空を返す。

## API

`cheapest_tagged_stock_dispatch(items,wants)`。価格・ラベルは非負32ビット。ラベルの重複や複数ラベルを持つ品も二重販売しない。

~~~cpp
#include "daily/algorithm/CheapestTaggedStockDispatch.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TaggedSaleItem> p{ {5,{1,2}},{8,{1}} };std::vector<std::uint32_t>q{2,1,2};auto z=cheapest_tagged_stock_dispatch(p,q);assert(z[0]==0 && z[1]==1 && !z[2]);
}
~~~

## 正当性と計算量

各ラベルの候補を価格・番号順に整列する。売れたという状態を全ラベルで共用し、当該ラベルを次に使う時に売済みを飛ばす。各候補はそのラベル内で高々一度読まれる。

品数 $N$、ラベルの延べ数 $T$、客数 $Q$ で時間 $O(N+(T+Q)\log(T+2))$、空間 $O(N+T+Q)$。
