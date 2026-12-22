---
title: 費用の小さい順に列挙する長方形割当
documentation_of: ../../daily/optimization/KBestAssignments.hpp
---

行から列への割当費用に対して、全行に相異なる列を割り当てる方法を、費用総和の小さい順に最大 $K$ 通り求める。

## API

- `k_best_assignments(cost,k)`：行列の各要素は `optional<int64_t>`。値のない辺は使えない。
- 結果は重複のない割当の列で、各要素は費用 `cost` と行番号順の0始まりの列番号 `column` を持つ。同費用の順序は保証しない。割当不能・$K=0$・$N>M$ は空。$N=0$ かつ $K>0$ なら費用0の空の割当1通り。

## 使用例

禁止辺を `nullopt` で渡し、最小費用と次に小さい割当を得る。

~~~cpp
#include "daily/optimization/KBestAssignments.hpp"
#include <cassert>
#include <cstdint>
#include <optional>
#include <vector>

int main() {
    using namespace eez::daily;
    using C = std::optional<std::int64_t>;
    const std::vector<std::vector<C>> a{ {1,5,std::nullopt}, {2,8,4}};
    const auto r = k_best_assignments(a, 2);
    assert(r.size() == 2 && r[0].cost == 5 && r[1].cost == 7);
    assert(r[0].column[0] == 0 && r[0].column[1] == 2);
}
~~~

## 制約（適用条件）

- 行の長さが一致しなければ `std::invalid_argument`。有効な費用の絶対値は $\lfloor(\lfloor(2^{63}-1)/(8(N+1))\rfloor-1)/(2N+1)\rfloor$ 以下（超過は `std::out_of_range`）。$K=0$ でも形状と費用範囲を検査する。
- Murty 法で接頭辞固定と辺禁止に分割し、各部分問題を長方形のハンガリー法で解く。入力の検査に $O(NM)$（空行を除く場合）、探索は $1\le N\le M$、$K>0$ で $O(KN(N^2M+\log K))$。空間は $O(NM+KN(N+M))$。$K$ と行数が小さい場合に向く。

検索例：最適・次善の割当、割当候補上位K件、Murty k-best rectangular assignment with forbidden edges.
