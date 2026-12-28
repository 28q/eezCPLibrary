---
title: 各人の給与帯と総予算に従い、給与の中央値を最大化する
documentation_of: ../../daily/algorithm/SalaryBandMedianBudget.hpp
---

奇数人それぞれに下限・上限を持つ整数を割り当てる。合計は予算以下とする。 中央値の最大値、または最低総額も払えない場合は解なしを返す。

## API

`salary_band_median_budget(bands,budget)`。各端点は非負32ビット。奇数人、100万以下。

~~~cpp
#include "daily/algorithm/SalaryBandMedianBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {1,7},{2,4},{5,5} };assert(salary_band_median_budget(a,10)==4);
}
~~~

## 正当性と計算量

中央値を $t$ 以上とするには半数超が $t$ 以上であることが必要十分。下限から既に達する人を数え、引き上げ可能な人のうち元の下限が大きい人から不足人数だけ上げると最小総費用。二分探索する。

時間 $O(N\log N+N\log V)$、空間 $O(N)$。$V$ は最大上限（2未満は定数扱い）。
