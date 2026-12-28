---
title: 各週に価格と需要の選択肢があるとき、売上を最大にする価格列を求める
documentation_of: ../../daily/algorithm/PerPeriodPriceMenuInventory.hpp
---

初期在庫と、各期に選べる(価格,需要)が与えられる。毎期一つ選び、在庫と需要の小さい方だけ即時に販売する。在庫追加はない。 最大総売上と各期の選択番号を返す。同額なら価格列を辞書順最小にする。同じ期の同価候補では、以降の同点を避けるため価格重複は認めない。

## API

`per_period_price_menu_inventory(stock,menus)`。各期の価格は相異なる非負32ビット。状態数・試行数に上限がある。選択番号は0始まり。

~~~cpp
#include "daily/algorithm/PerPeriodPriceMenuInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::pair<std::uint32_t,std::uint32_t>>>m{ { {5,2},{1,0} },{ {9,1} } };auto z=per_period_price_menu_inventory(2,m);assert(z.revenue==10 && z.choice[0]==0);
}
~~~

## 正当性と計算量

最後の期から、残在庫ごとの最大将来収入を更新する。価格を決めた後の販売量は一意なので、即時収入と残量状態での最適値の和を比較すればよい。収入同点なら先頭価格の安い選択で辞書順を確定する。

在庫 $S$、期数 $W$、全候補数 $K$ に対して時間 $O((S+1)K+K\log(K+2))$、空間 $O((S+1)(W+1)+K)$。
