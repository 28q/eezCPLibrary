---
title: DAGの等確率出辺選択で一辺まで除去したときの最小期待到達手数
documentation_of: ../../daily/algorithm/UniformForkClosure.hpp
---

## 問題

各非終点で出辺を等確率に選ぶ前向き道路網。行き止まりを作らず一本まで閉鎖した場合の最少期待手数と辺。

## API

`uniform_fork_closure(n,arcs,start)`。全道路は頂点番号の昇順で、頂点 $N-1$ だけが終点、他の頂点には少なくとも一本の出辺が必要。`(long doubleの期待値,辺ID)` を返し、閉鎖不要なら `-1`。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

後ろ向き DP で各都市からの期待残距離 $E$、順向き DP で各都市への到達確率 $p$ を計算する。分岐 $u$ で閉鎖するなら $E$ が最大の行先を消せばよい。そのとき変化する始点の期待値は $p_u$ とその分岐点での局所的な減少量の積。DAG なので閉鎖によって $p_u$ や行先以降の期待値は変わらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformForkClosure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{0,2},{1,2}};
    auto p=uniform_fork_closure(3,e,0);assert(p.first==1 && p.second==0);
}
~~~
{% endraw %}
