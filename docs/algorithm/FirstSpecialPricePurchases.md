---
title: 各要素の初回選択費用と通常費用が異なる予算内最大選択数
documentation_of: ../../daily/algorithm/FirstSpecialPricePurchases.hpp
---

商品ごとに「最初に買う価格」と「二品目以降の通常価格」がある。各商品は 1 回までで、何か買うなら必ず一品を最初の価格で買う。 予算内の最大購入数と最初に選ぶ商品を含む購入順を求める。

## API

`special_first_purchases(costs,budget)` は元添字の購入順。各価格は非負32ビット、総商品数は32ビット以内。購入不可なら空。CF1791G2 は位置による初回・通常料金を前計算して渡す。

~~~cpp
#include "daily/algorithm/FirstSpecialPricePurchases.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {8,1},{2,9},{5,2} };
    auto p=special_first_purchases(a,5); assert(p.size()==3 && p.front()==1);
}
~~~

## 正当性と計算量

最初の商品 $i$ を決めた後は、残りを通常価格の安い順に買えばよい。通常価格で整列した累積和を用い、自分が上位 $k$ に入る場合だけ $k+1$ 個の和から自身を引く。残余予算で買える個数を二分探索し、全ての初回候補を比較する。

時間 $O(N\log N)$、空間 $O(N)$。
