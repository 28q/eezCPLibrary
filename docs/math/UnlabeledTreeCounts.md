---
title: ラベルなし木の頂点数別の個数
documentation_of: ../../daily/math/UnlabeledTreeCounts.hpp
---

## 問題

頂点数の上限 \(N\) が与えられる。同型な木を同一視した、根付き木と根なし木の個数を頂点数ごとに求める。

## API

`unlabeled_tree_counts<T>(n)`

`rooted` と `unrooted` の添字が頂点数。頂点数 0 には 0 を返す。
型は必要な割り算が正確に行えるものを使う。剰余型では、必要な正整数と 2 が単元であること。固定幅整数の中間積のあふれは検査しない。

## 計算量

時間 \(O(n^2)\)、領域 \(O(n+1)\)。

## 使用例

~~~cpp
#include "daily/math/UnlabeledTreeCounts.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto a=eez::daily::unlabeled_tree_counts<long long>(5);
    assert(a.rooted[5]==9 && a.unrooted[5]==3);
}
~~~
