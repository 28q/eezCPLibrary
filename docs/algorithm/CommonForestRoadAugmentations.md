---
title: 二森林の両方を非巡回に保つ最大共通辺追加
documentation_of: ../../daily/algorithm/CommonForestRoadAugmentations.hpp
---

## 問題

同じ駅集合上の二つの森に、同一の新しい道路を順次加える。どちらにも閉路を作らず追加可能な最多の道路集合を求める。

## API

`CommonForestRoadAugmentations::maximum(n,first,second)` は 0 始まりの頂点対列を返す。`first`・`second` はそれぞれ森でなければならない。

## 計算量

時間 $O(N\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

基準駅 0 と両方の森で非連結な駅を順に 0 と結ぶ。以後すべての駅は少なくとも一方で 0 に属する。第一の森で 0 の外の成分の代表と、第二の森で 0 の外の成分の代表を一つずつ結ぶと、どちらでも閉路を作らず成分が一つ減る。一方が連結になるまで続くので、追加数は初期成分数の小さい方から 1 を引いた上限に一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CommonForestRoadAugmentations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using E=std::pair<int,int>;
    std::vector<E> a{{1,2}},b{{0,1}};
    auto edges=CommonForestRoadAugmentations::maximum(3,a,b);
    assert(edges.size()==1);
}
~~~
{% endraw %}
