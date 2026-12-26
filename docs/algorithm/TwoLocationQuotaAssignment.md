---
title: 二会場の定員を満たす最小費用の配属を求める
documentation_of: ../../daily/algorithm/TwoLocationQuotaAssignment.hpp
---

全員を二会場のいずれかへ派遣する。人ごとに両会場への非負費用があり、第一会場にはちょうど $K$ 人を送る。 合計費用が最小となる第一会場の人の添字を求める。

## API

`first_site_assignment(costs,k)` は第一会場に送る添字を返す。入力費用は32ビット、$0\le K\le N$。和を取らないため最適配属の計算に総費用の幅は不要。

~~~cpp
#include "daily/algorithm/TwoLocationQuotaAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {10,20},{30,200},{400,50},{30,20} };
    auto p=first_site_assignment(a,2); assert(p[0]==1 && p[1]==0);
}
~~~

## 正当性と計算量

全員を第二会場に割り当てたと仮定すると、第一会場へ変更する追加費用は $a_i-b_i$。追加費用の小さい順に $K$ 個を選べばよく、逆転があれば交換して改善できる。

時間 $O(N\log N)$、空間 $O(N)$。
