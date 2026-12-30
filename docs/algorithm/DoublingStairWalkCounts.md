---
title: 上向き移動 2^j と連続不可の −1 移動による目標座標への手順数
documentation_of: ../../daily/algorithm/DoublingStairWalkCounts.hpp
---

位置1から始める。上向き移動幅は順に1,2,4,…、下向き移動幅は1で連続不可とする。負の座標は許さない。整数 K に止まる手順を数える。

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
