---
title: ラベルなし木の頂点数別の個数
documentation_of: ../../daily/math/UnlabeledTreeCounts.hpp
---

## 問題

頂点数の上限 \(N\) が与えられる。子の左右や並び順を区別せず、同型な木を同一視した、根付き木と根なし木の個数を頂点数ごとに求める。

## API

`unlabeled_tree_counts<T>(n)`

`rooted` と `unrooted` はともに長さ $n+1$ で、添字が頂点数。頂点数0の値は両方0で空の木を数えない。
型は必要な割り算が正確に行えるものを使う。剰余型では $1,\ldots,n-1$ が単元であること。$n\ge2$ のときは根なし木の計算で2の逆元も必要。
整数型では各除算が正確に割り切れる。ゼロ除算や、得た商を掛け戻して一致しない場合は `std::domain_error`。固定幅整数の中間積のあふれは検査しない。

## 計算量

$n>0$ で時間 $O(n^2)$、領域 $O(n)$。$n=0$ はいずれも定数。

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
