---
title: 有向グラフ歩道の同一頂点ラベル最大出現数
documentation_of: ../../daily/algorithm/MaximumRouteLabelMultiplicity.hpp
---

## 問題

頂点に標識の付いた有向道路網に対し、どれか一種類の標識を通る回数が最多となる歩行の値を求める。閉路があれば上限なしとする。

## API

`MaximumRouteLabelMultiplicity::value(label,arcs)` は `optional<int>` を返す。標識の整数値に上下限はない。空グラフは 0、閉路があれば `nullopt`。

## 計算量

異なる標識数を $C$ として、時間 $O(N\log N+C(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

まず入次数により頂点を取り出し、全頂点を取り出せないなら閉路のどれかの標識を何度でも通れる。取り出せた場合は標識を一つ固定し、各頂点で終わる道のその標識の最多出現数をトポロジカル順に伝播する。標識ごとの配列を使い回す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumRouteLabelMultiplicity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> tag{8,4,8};
    std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    assert(MaximumRouteLabelMultiplicity::value(tag,e)==2);
}
~~~
{% endraw %}
