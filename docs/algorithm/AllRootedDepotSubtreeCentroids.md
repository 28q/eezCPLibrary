---
title: 各部分木を一点除去で半分以下に分ける重心
documentation_of: ../../daily/algorithm/AllRootedDepotSubtreeCentroids.hpp
---

## 問題

根付き木が与えられる。各駅を根とする部分木について、一駅を除くと残る各連結成分が元の部分木の半分以下になる重心を一つ求める。

## API

`centroids(parent)` は各頂点番号に対応する重心の頂点番号を返す。重心が二つなら、部分木の根に近い方を選ぶ。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

部分木 $S$ の中でサイズが $|S|/2$ より大きい子がある間は、その子に進まなければ重心になれない。その子は必ず最大の子で、進まなくなった地点では親側も含め全成分が半分以下。最大子を繰り返すポインタをダブリングして、全駅それぞれの停止点を対数時間で探す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AllRootedDepotSubtreeCentroids.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>p{-1,0,1,2};auto a=AllRootedDepotSubtreeCentroids::centroids(p);
    assert(a[0]==1 && a[1]==2);
}
~~~
{% endraw %}
