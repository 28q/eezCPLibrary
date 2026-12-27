---
title: 他店との営業枠の重なり個数で利益が決まるとき、最良の営業日程を求める
documentation_of: ../../daily/algorithm/WeeklyOverlapShopProfits.hpp
---

共通の $W$ 枠から一つ以上の営業枠を選ぶ。各他店には営業枠の集合と、重なりがちょうど $c$ 枠のときの符号付き利益表がある。 総利益を最大化する枠集合と利益を返す。

## API

`weekly_overlap_shop_profits(w,shops)`。各 `OverlapProfitShop{mask,profit}` は $W+1$ 個の符号付き32ビット利益。枠数1..20、店舗数32ビット以下。

~~~cpp
#include "daily/algorithm/WeeklyOverlapShopProfits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<OverlapProfitShop> s{ {3,{0,5,2}},{1,{2,-1,0}} }; auto z=weekly_overlap_shop_profits(2,s); assert(z.profit==7 && z.mask==2);
}
~~~

## 正当性と計算量

非空の各営業マスク $s$ について、店のマスク $m$ と重なる時間数は $\mathrm{popcount}(s\mathbin{\&}m)$。各店の対応する表を加え、すべてのマスクの最大を取ればよい。

店数 $N$ に対し時間 $O((N+1)2^W)$、入力以外の空間 $O(1)$。
