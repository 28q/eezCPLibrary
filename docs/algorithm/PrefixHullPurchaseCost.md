---
title: 区間商品の凸包内が無料になるとき、各入荷接頭辞で全範囲を得る最小費用を求める
documentation_of: ../../daily/algorithm/PrefixHullPurchaseCost.hpp
---

閉区間と価格を持つ商品が順に入荷する。購入した区間の最左点と最右点の間は全て無料で手に入る。 各接頭辞について獲得範囲を最大にし、そのための最小費用と購入すべき高々二件の番号を返す。

## API

`prefix_hull_purchase_cost(items)`。端点は符号付き32ビット、価格は非負32ビット。結果の同じ番号二つは一件購入を表す。

~~~cpp
#include "daily/algorithm/PrefixHullPurchaseCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<HullPurchaseOffer> a{ {2,4,20},{7,8,22},{2,8,38} }; auto z=prefix_hull_purchase_cost(a);assert(z[1].cost==42 && z[2].cost==38);
}
~~~

## 正当性と計算量

最大範囲には現在の左端・右端がともに必要であり、中間の商品は不要。両端を一件で含む最安商品と、各端を別々に覆う最安二件の合計を比較する。新しい端が出た場合、これまでの両端商品候補を無効にする。

時間 $O(N)$、出力以外の空間 $O(1)$。
