---
title: 木の全頂点を K 頂点の頂点素パスへ分解
documentation_of: ../../daily/algorithm/EqualVertexPathPartition.hpp
---

## 問題

木と正の $K$ が与えられる。全駅を、それぞれちょうど $K$ 個の駅を通る互いに頂点素な単純路に分割できるか判定し、可能なら分割を一つ求める。

## API

`partition(parent,k)` は各路線を端から並べた `optional<vector<vector<int>>>` として返す。$K=1$ なら一駅ずつ。頂点を分割するので路線間で頂点を共有しない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

頂点 $v$ の下の駅がちょうど $K$ の倍数なら、その部分木から親側へ路線を伸ばすことはできない。辺を横切る唯一の路線があるとすれば、その片側は $1$ 以上 $K-1$ 以下の駅を使うからである。逆も同様で、どの親辺を使うかは部分木サイズの余りだけで強制される。この強制森の各成分に対して次数が二以下で、ちょうど $K$ 駅かを検査し端から復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EqualVertexPathPartition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,2,3,4};auto a=EqualVertexPathPartition::partition(p,3);
    assert(a && a->size()==2 && (*a)[0].size()==3);
}
~~~
{% endraw %}
