---
title: 各残存連結成分が単色となる単一頂点削除の全候補
documentation_of: ../../daily/algorithm/OneHubMonochromeBranches.hpp
---

## 問題

色付き木から一駅を取り除く。残る各連結成分内で色が一定となるような全ての駅を求める。

## API

`one_hub_monochrome_branches(parent, color)`。色ラベルは任意の `int`。1 頂点や単色の木では全頂点が候補。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

残された各連結成分が単色であることと、異色の両端を持つ辺が一本も残らないことは同値。除去で消えるのはその頂点に接する辺だけなので、接続する異色辺数が全異色辺数に一致すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneHubMonochromeBranches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((one_hub_monochrome_branches({-1,0,1},{0,1,0})==std::vector<int>{1}));
}
~~~
{% endraw %}
