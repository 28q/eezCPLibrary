---
title: 指定の高さと直径を持つ木の構成
documentation_of: ../../daily/algorithm/PrescribedHeightDiameterTree.hpp
---

## 問題

頂点数・根からの最大距離・木の直径が与えられる。すべてを満たす無重み木を一つ構成する。

## API

`build(n,d,h)` は辺数で測った直径 `d`、根の高さ `h` を実現する木を返す。

## 計算量

時間・空間ともに \(O(N)\)。

## なぜ正しいか

根から長さ \(h\) と \(d-h\) の二本の腕を作る。二本目があれば余った葉を根に、一本だけなら腕の最初の頂点に付ける。高さ・直径とも増えない。逆に高さは直径以下、直径は高さの二倍以下で、直径1の木には二頂点しかない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PrescribedHeightDiameterTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=PrescribedHeightDiameterTree::build(5,3,2);
    assert(p && p->size()==5);
}
~~~
{% endraw %}
