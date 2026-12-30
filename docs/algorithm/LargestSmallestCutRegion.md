---
title: K 辺削除後の最小木連結成分サイズ最大化
documentation_of: ../../daily/algorithm/LargestSmallestCutRegion.hpp
---

## 問題

木でちょうど K 本の道路を外す。残った区域のうち最小の頂点数を最大化する。

## API

`largest_smallest_cut_region(parent, k)` は `{minimum_size, cut_child}` を返す。`cut_child` の各頂点とその親の間を切る。$0\le K<N$。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

大きさ下限を固定し、子から残った頂点をまとめ、初めて下限に届いた部分木を一つ確定する。ここで確定しても、どの分割でもその部分木と外部を結ぶ区域は高々一つであり、達成できる区域数を減らさない。必要数以上なら余分な切断を戻せる。後順で先頭の $K$ 本だけを残せば、それらに含まれないもう一つの確定区域が根側に残る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LargestSmallestCutRegion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=largest_smallest_cut_region({-1,0,1,2,3},1);
    assert(s.minimum_size==2 && s.cut_child.size()==1);
}
~~~
{% endraw %}
