---
title: 等人数・同値なしの班編成で班内の幅合計を最小にする
documentation_of: ../../daily/algorithm/DistinctGroupSpread.hpp
---

多重集合を $K$ 個の非空・同人数の班に完全分割する。同一班の値はすべて相異なる。 各班の最大値と最小値の差の総和の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_distinct_group_spread(values,k)`。解なしなら `nullopt`、$K=0$ は空入力のときのみ値 0。上限 $N=16$ を超えれば `length_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DistinctGroupSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_distinct_group_spread(A{1,2,1,4},2)==4);
}
~~~

## 正当性と計算量

各個体の使用済みマスクに最小コストを記録する。規定人数で同一値を持たない部分集合だけを次の班として追加する。班の順は無関係なので、残る最小の未使用添字を次の班に含めても解は失われない。

要素数 $N$ として時間 $O(N^2 2^N+3^N)$、追加空間 $O(2^N)$。
