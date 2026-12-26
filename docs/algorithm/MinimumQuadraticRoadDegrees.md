---
title: 次数二乗に都市別重みを掛けた維持費が最小の道路木を設計する
documentation_of: ../../daily/algorithm/MinimumQuadraticRoadDegrees.hpp
---

## 問題

各都市の非負重みから、全体を木で結び次数二乗に比例する維持費が最小になる次数と総費用を求める。

## API

`minimum_quadratic_road_degrees(weights)` は `{cost, degree}`。0 以上の `uint32_t` 重みを使い、0 または 1 頂点の費用は 0。総費用が `uint64_t` の範囲外なら例外。

## 計算量

$N$ 頂点に対して時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

$N\ge2$ なら各次数は 1 以上、合計は $2N-2$ である。逆にこの条件を満たす次数は、各頂点を次数より一回少なく並べた Prüfer 列から木で実現できる。全頂点を次数 1 から始め、残る $N-2$ 回は一段増やす追加費用 $(2d+1)w$ の小さい順に選ぶ。同一頂点の追加費用は非減少なので、この貪欲法が最小。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumQuadraticRoadDegrees.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=minimum_quadratic_road_degrees({2,3,5});
    assert(r.cost==16 && r.degree==std::vector<int>({2,1,1}));
}
~~~
{% endraw %}
