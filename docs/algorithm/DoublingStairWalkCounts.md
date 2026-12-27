---
title: 倍増する上り幅と単発の下りで指定段に止まる手順数
documentation_of: ../../daily/algorithm/DoublingStairWalkCounts.hpp
---

1 段目から始める。上りは順に $1,2,4,\ldots$ 段、下りは 1 段で連続不可、負段へは降りられない。整数 $K$ 段目で止まる異なる手順数を求める。

## API

`eez::daily::doubling_stair_walk_counts(k)`

途中で同じ段に着いても止まらず続行してよい。0 手で終了する経路を含む。 入力は uint32_t、出力は uint64_t。

**計算量：** $O(B^2)$ 時間、$O(B)$ 空間（$B=32$ ビット）。

## 使用例

~~~cpp
#include "daily/algorithm/DoublingStairWalkCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(doubling_stair_walk_counts(1)==4);
}
~~~

## 成立する理由

上りを $j$ 回行うと下りなしで $2^j$ 段。下りの位置は上りの間と両端の $j+1$ 個から相異なる $2^j-K$ 個を選べばよい。この配置は必ず非負段を保つ。$j\ge33$ は到達しない。

**関連問題：** [LC3154](https://leetcode.com/problems/find-number-of-ways-to-reach-the-k-th-stair/)
