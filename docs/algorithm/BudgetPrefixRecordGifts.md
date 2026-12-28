---
title: 配布予算と個別上限を守り、各時点の最高配布数の総和を最大化する
documentation_of: ../../daily/algorithm/BudgetPrefixRecordGifts.hpp
---

順に届く荷の個別上限と総予算 $K$ を与える。各位置に非負整数を配る。 全接頭辞での最大配布数の合計を最大化した値を返す。

## API

`budget_prefix_record_gifts(caps,k)`。$K\le400$、入力長100万以下。

~~~cpp
#include "daily/algorithm/BudgetPrefixRecordGifts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>c{1,0,3,0};assert(budget_prefix_record_gifts(c,4)==8);
}
~~~

## 正当性と計算量

新記録以外の配布は0でよい。高さ $h$ の初出はその高さを許す先頭位置まで前倒しできる。同じ位置になる二記録は大きい方だけでよい。直前の高さと予算から新記録に遷移し、増分に残長を掛ける。

時間 $O(N+K^3)$、空間 $O(K^2)$。
