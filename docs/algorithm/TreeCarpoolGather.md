---
title: 木の各頂点から根への定員付き移送の最小費用
documentation_of: ../../daily/algorithm/TreeCarpoolGather.hpp
---

## 問題

木の各頂点の乗客数と各辺を上る車の定員が与えられる。合流点で自由に乗り換えられるとき、全員を根へ運ぶ最小の延べ走行回数を求める。

## API

`tree_carpool_gather(parent,people,seats)` は最小延べ走行回数・各辺で必要な便数を返す。

people, seats は uint64_t 配列。非根 v の辺定員は正。各頂点で必要な台数の車を用意でき、下向き移動は不要。by_child[v] は親へ向かう便数。部分木の乗客数（根を除く）と戻り値は uint64_t に収まる必要がある。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

根への経路は一意なので、ある辺の通過人数はその下の部分木の人口に等しい。各辺で定員まで詰めて最後の端数だけ別便にすれば、全ての辺の切り上げ下界を同時に達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeCarpoolGather.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1}; std::vector<std::uint64_t> people{0,1,3}, seats{0,3,2};
    auto r=tree_carpool_gather(parent,people,seats);
    assert(r.trips==4);
}
~~~
{% endraw %}
