---
title: 符号付き頂点重みの木を等重み三成分へ切断する二辺
documentation_of: ../../daily/algorithm/EqualThirdsTreeCuts.hpp
---

## 問題

頂点荷重付き木で二辺を取り除く。三成分の荷重和が等しくなる切断辺を求める。

## API

`choose(parent,weight)` は親 −1 の根を持つ木と符号付き32ビット荷重を受け取る。返値は根でない0始まりの頂点の組。

## 計算量

時間・空間ともに \(O(N)\)。

## なぜ正しいか

全荷重の三分の一を \(T\) とする。葉側から未切断の残量が \(T\) になった部分木を切る。二切断の解が互いに素なら各解部分木で少なくとも一回、入れ子なら内側で一回、外側の総和 \(2T\) から一回分を除いた残りでもう一回切れる。別の場所で先に二回切れればそれ自体が解である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EqualThirdsTreeCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=EqualThirdsTreeCuts::choose({-1,0,1},{2,2,2});
    assert(z && z->first!=z->second);
}
~~~
{% endraw %}
