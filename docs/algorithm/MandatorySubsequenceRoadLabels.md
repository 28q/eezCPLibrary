---
title: 全到達経路で指定ラベル列の接頭辞が部分列となる最大長
documentation_of: ../../daily/algorithm/MandatorySubsequenceRoadLabels.hpp
---

## 問題

頂点列の標識と指定部分列に対して、各終点へのどの経路でも先頭何個の標識が順に現れるか。

## API

`mandatory_road_prefix(labels,arcs,start,pattern)` は指定頂点から各頂点について、すべての経路に部分列として含まれる `pattern` の最大接頭辞長。頂点標識は `int`、開始点を含み、有向道を使用。到達不能は -1。

## 計算量

時間 $O(N+M)$、空間 $O(N+M)$。

## なぜ正しいか

各経路で部分列を先頭から貪欲に照合する。ある都市で照合済み長が小さい方は、その後どの道を選んでも大きい方以下にとどまるため最小値一つで十分。各遷移の増分は 0/1 で、増分は負にならないため 0–1 BFS で最小値が確定する。経路中の閉路を除くと照合済み長は増えないので単純路に限っても答えは同じ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MandatorySubsequenceRoadLabels.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>labels{1,2,1,3},word{1,2};std::vector<std::pair<int,int>>e{{0,1},{0,2},{1,3},{2,3}};
    assert(mandatory_road_prefix(labels,e,0,word)[3]==1);
}
~~~
{% endraw %}
