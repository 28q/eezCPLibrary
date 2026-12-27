---
title: 同一路線グループの駅対距離を色ごとに合計
documentation_of: ../../daily/algorithm/SameLineTerminalDistanceTotals.hpp
---

## 問題

重み付き木の各駅にグループ名がある。両端のグループが同じ駅対について、その木上距離の総和をグループごとに求める。

## API

`SameLineTerminalDistanceTotals::solve(parent, color, length)`。親と整数の駅色、各親辺の 32 bit 非負長（根は無視）から、`map<int,uint64_t>` を返す。一駅だけの色も 0 として残す。色別合計が 64 bit を超えたら例外。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

色ごとの駅を、その LCA だけ加えた小さな木へまとめる。辺の下に同色駅が $s$ 個、全体に $k$ 個なら、その辺を通る該当対は $s(k-s)$ 個。その数に元の道のりを掛けて全辺を足す。各色で作る木の頂点数はその色の駅数の二倍以内。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SameLineTerminalDistanceTotals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,1}, c{4,2,4};const std::vector<std::uint32_t> w{0,1,3};
    auto r=SameLineTerminalDistanceTotals::solve(p,c,w);
    assert(r.at(4)==4 && r.at(2)==0);
}
~~~
{% endraw %}
