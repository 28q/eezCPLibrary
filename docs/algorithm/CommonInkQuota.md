---
title: どの印刷機でも単独で賄える共通の色配合を指定総量だけ作る
documentation_of: ../../daily/algorithm/CommonInkQuota.hpp
---

各印刷機に色別容量がある。どの印刷機一台だけに任せても同じ配合を出力でき、全色の使用量合計はちょうど $T$ とする。 条件を満たす色ごとの整数使用量を一例返し、無理なら解なし。

## API

`common_ink_quota(capacities,total)`。機械一台以上、全行同じ色数。各セル非負32ビット、必要総量非負64ビット。0色では目標0だけ可能。

~~~cpp
#include "daily/algorithm/CommonInkQuota.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>>a{ {2,7},{4,3} }; auto z=common_ink_quota(a,5); assert(z && (*z)[0]==2 && (*z)[1]==3 && !common_ink_quota(a,6));
}
~~~

## 正当性と計算量

全機で使える各色の上限はその列の最小値。それらの直積の中で所要量を満たせばよい。順に必要残量と列上限の小さい方だけ使うと、総容量が足りる場合だけ残量が0になる。

機械数 $M$、色数 $C$ に対し時間 $O(M(C+1))$、空間 $O(C)$。
