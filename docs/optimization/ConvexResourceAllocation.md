---
title: 凸費用の整数資源配分
documentation_of: ../../daily/optimization/ConvexResourceAllocation.hpp
---

各箱の個数の上下限と、個数を一つ増やす費用が与えられる。合計個数を指定値に固定して、総費用を最小にする配分を求める。

## API

- `convex_resource_allocation(bounds, total, marginal)`：上下限は `ResourceBounds{lower,upper}`。`marginal(i,j)` は箱 $i$ の個数を $j$ から $j+1$ に増やす費用。
- `marginal(i,j)` は $\mathrm{lower}_i\le j<\mathrm{upper}_i$ に対して呼び出され、同じ組では同じ値を返すこと。
- 結果の `amount` が最適配分。`last_marginal` は下限を超えて割り当てた単位のうち最大の費用で、追加不要なら `nullopt`。条件を満たす配分がなければ結果自体が `std::nullopt`。下限が上限を超える箱があれば、実現可能性の判定より先に `std::invalid_argument`。
- 最大費用で同点なら入力順に追加する。下限状態での費用は全候補に共通なので不要。総費用は返さない。必要なら呼出側で下限費用と選んだ増分費用を合計する。

## 使用例

下限から3個増やす。選ぶ増分費用は1、2、3で、箱2つの最終個数は2個ずつ。

~~~cpp
#include "daily/optimization/ConvexResourceAllocation.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>

int main() {
    using namespace eez::daily;
    const ResourceBounds bounds[]{ {1,3}, {0,3}};
    const auto r = convex_resource_allocation(bounds, 4, [](std::size_t i, std::uint64_t j) {
        return 2 * static_cast<std::int64_t>(j) + (i == 1 ? 1 : 0);
    });
    assert(r && r->amount[0] == 2 && r->amount[1] == 2 && r->last_marginal == 3);
}
~~~

## 制約（適用条件）

- 個数と上下限は符号なし64ビット、増分費用は符号付き64ビット。各箱の増分費用は単調非減少。
- 箱数を $N$、最大の上下限幅を $W$ とすると、増分費用の計算が定数時間の場合、$W\ge2$ で時間 $O(N\log W)$、$W\le1$ では $O(N)$。追加領域は $O(N)$。この上界では、費用全域の二分探索に高々64段、各箱の二分探索に幅に対する対数回を使う。実現不能・追加不要なら上下限の確認だけで、増分費用を評価しない。合計個数に比例する反復はしない。
