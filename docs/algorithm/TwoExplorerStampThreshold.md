---
title: 辺の順次追加で二頂点の所属連結成分の和集合サイズが閾値に達する時刻
documentation_of: ../../daily/algorithm/TwoExplorerStampThreshold.hpp
---

## 問題

道路が固定順に一つずつ開く。二人の始点と必要な相異なる訪問数から必要な最初の辺番号を求める。

## API

`two_explorer_thresholds(n,roads,queries)`。`StampVisit{a,b,need}` の二人が同じ始点でもよい。開通前に達成なら 0、不可能なら -1。入力順の道路本数を返す。

## 計算量

$M$ 本の道路と $Q$ 組について時間 $O((N+M+Q)\log(M+2)\alpha(N))$、空間 $O(N+M+Q)$。

## なぜ正しいか

ある開通時点で訪ねられる人数は二つの連結成分の和集合サイズであり、これは開通本数に対して単調。全クエリの二分探索中点を開通日でまとめ、同じ走査・同じ Union-Find で比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoExplorerStampThreshold.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>e{{0,1},{2,3}};std::vector<StampVisit>q{{0,2,4},{0,0,3}};
    assert((two_explorer_thresholds(4,e,q)==std::vector<int>{2,-1}));
}
~~~
{% endraw %}
