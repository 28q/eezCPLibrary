---
title: 三つの異なる添字で一値が他二値の積となる選び方を重複なく数える
documentation_of: ../../daily/algorithm/MultiplicativeIndexTriples.hpp
---

非負整数の列が与えられる。三つの異なる添字を選び、その三値のいずれかが他の二値の積なら一組とする。複数の等式を満たしても同じ三添字は一回だけ数える。 条件を満たす添字三つ組の個数を返す。

## API

`multiplicative_index_triples(values)`。非負32ビット整数100万件以下。答えは64ビット整数。

~~~cpp
#include "daily/algorithm/MultiplicativeIndexTriples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,0,1,2,2,4}; assert(multiplicative_index_triples(a)==6);
}
~~~

## 正当性と計算量

0を含む三つ組は0が二個以上なら成立。残りの正の値を昇順 $x\le y\le z$ に並べると $xy=z$ を調べればよい。$x=1$ は $(1,1,1)$ と $(1,y,y)$ に分ける。$2\le x\le y$ では $xy>y$ なので、各値の頻数の積（$x=y$ なら二項係数）で一回だけ数えられる。

異なる値数 $D$ として時間 $O((N+D^2)\log(D+2))$、空間 $O(D)$。
