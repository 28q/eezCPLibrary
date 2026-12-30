---
title: 木から高さ2の等分岐部分木を抽出する最大頂点数
documentation_of: ../../daily/algorithm/UniformTwoLevelDepotTree.hpp
---

## 問題

木の中に、中心から $x$ 本の枝を出し、各枝にちょうど $y$ 枚の葉を付けた部分木を残す。正の $x,y$ を選んで残せる駅数の最大値と中心を求める。

## API

`maximum(parent)` は最適な `{size, center, arms, leaves_per_arm}` を一つ返す。該当する三駅以上の形がなければ `nullopt`。残す形は連結なので他頂点を除去するだけでよい。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

中心候補の各隣接駅 $v$ には、中心のほかに次数から一を引いた数の隣接駅がある。木なので異なる枝の候補葉は重ならない。大きい順の $x$ 番目を $y$ に選べば、その枝数での最大の一様葉数になる。各中心・各 $x$ を試す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformTwoLevelDepotTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1,1,2,2};auto a=UniformTwoLevelDepotTree::maximum(p);
    assert(a && a->size==7 && a->arms==2 && a->leaves_per_arm==2);
}
~~~
{% endraw %}
