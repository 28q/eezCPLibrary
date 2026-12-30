---
title: 木上の片方向のトークン併合による集約
documentation_of: ../../daily/algorithm/TreePebbleGather.hpp
---

## 問題

木の初期石数と各頂点の交換レート $k_v$ が与えられる。非根 $v$ の石を $k_v$ 個消費して親に1個作る操作で、根に集められる最大個数を求める。

## API

`tree_pebble_gather(parent,stock,k)` は根の最大個数・各頂点の圧縮操作回数を返す。

stock と k は uint64_t 配列。非根の k は1以上。trips[v] 回を子から順に実行する。根の trips は0。答えや返却する操作回数が uint64_t に入らなければ overflow_error。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

子で余った石は他へ動かせず、子から親へ送る量を増やしても損はない。後順で使える商を全て送り、端数はその場に残す。実装は商と余りを別々に加えて、一時的な石数だけが大きくなっても計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePebbleGather.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1};
    std::vector<std::uint64_t> p{0,0,8}, k{0,2,2};
    auto r=tree_pebble_gather(parent,p,k);
    assert(r.collected==2 && r.trips[2]==4);
}
~~~
{% endraw %}
