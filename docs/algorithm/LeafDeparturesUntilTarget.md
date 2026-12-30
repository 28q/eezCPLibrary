---
title: 葉削除で指定頂点を除去できるまでの最少頂点数
documentation_of: ../../daily/algorithm/LeafDeparturesUntilTarget.hpp
---

## 問題

木の葉を一駅ずつ取り除き、孤立駅も最後に取り除ける。指定駅を取り除くまでに必要な廃駅数の最小値を各候補駅について求める。

## API

`counts(parent)` は 0 始まりの各駅に対する最少作業回数を列で返す。`parent` は根一つを `-1` とする木。対象の廃駅自体も一回に数える。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

対象駅を除いたときに残る枝のうち、対象駅を葉として外す時点で残せるのは高々一本。任意の一本を残して他の枝を外側から全て刈ればこの上限が達成できる。よって最大の枝だけを残し、対象ごとに $N$ からその大きさを引けばよい。各枝の大きさは根付き部分木サイズとその補集合から分かる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeafDeparturesUntilTarget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,1};auto a=LeafDeparturesUntilTarget::counts(p);
    assert(a[1]==3 && a[2]==1);
}
~~~
{% endraw %}
