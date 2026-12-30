---
title: 全葉の深さが一致するように木の葉を削除する最少回数
documentation_of: ../../daily/algorithm/UniformLeafDepthPruning.hpp
---

## 問題

根付き木の非根の葉を一つずつ除く。残った葉すべての深さが同じになるまでの最小削除数を求める。

## API

`UniformLeafDepthPruning::minimum(parent)` は `{removed,depth}` を返す。親配列は 0 始まりで、根だけを `-1` とする。1 頂点も許す。

## 計算量

頂点数を $N$ として時間・空間ともに $O(N)$。

## なぜ正しいか

葉の目標深度を $d$ とする。元の木の頂点 $v$ を残せる条件は、その深さが $d$ 以下で、部分木の最大深さが $d$ 以上であること。この条件を満たすすべての頂点は根への道ごと残せる。各頂点が寄与する深度区間を差分で加算し、残る頂点数が最大の深度を採る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformLeafDepthPruning.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1,3};
    auto a=UniformLeafDepthPruning::minimum(p);
    assert(a.removed==1 && a.depth==3);
}
~~~
{% endraw %}
