---
title: ビット詰めした二元行列の積
documentation_of: ../../daily/linear-algebra/PackedBitMatrixProduct.hpp
---

$\mathbf F_2$ 上の2つの行列に対して、その積を求める。

## API

- `PackedBitMatrix(rows,cols)`：全要素を0で作る。`get(i,j)` と `set(i,j,value)` で読み書きする。
- `a.multiply(b,block_bits=8)`：排他的論理和を加算とする行列積。ブロック幅は1～10。
- 長方形や空の行列を扱う。サイズ不一致は例外。SIMD命令に依存しない。

## 計算量

$N\times M$ と $M\times K$ の積に対し、幅 $B$ の区間ごとに行の排他的論理和を表にする。$W=\lceil K/64\rceil$ として時間 $O((1+M/B)(N+2^B)W)$、作業表は $O(2^B W)$ ワード。

~~~cpp
#include "daily/linear-algebra/PackedBitMatrixProduct.hpp"
#include <cassert>
int main() {
    eez::daily::PackedBitMatrix a(1,3),b(3,1);
    a.set(0,0);a.set(0,1);a.set(0,2);b.set(0,0);b.set(1,0);
    auto c=a.multiply(b);
    assert(!c.get(0,0));
}
~~~
