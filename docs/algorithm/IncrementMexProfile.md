---
title: 単位加算で各 MEX にする最小手数
documentation_of: ../../daily/algorithm/IncrementMexProfile.hpp
---

非負整数の多重集合 $P$ に対し、1 回で 1 要素を 1 増やす。 各 $k=0,\ldots,N$ を最小の欠けた非負整数にする最小手数を列挙する。

## API

名前空間は `eez::daily`。`increment_mex_costs(values)` は `vector<optional<uint64_t>>`。要素 $k$ が不可能なら `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/IncrementMexProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=increment_mex_costs(A{0,0,2}); assert(r[2]==2 && r[3]==1);
}
~~~

## 正当性と計算量

順に $0$ から $k-1$ をそろえる。元々存在する値は 1 個を予約する。足りない値はそれ未満で予約されていない最大の値を昇格させる。後のより大きな穴と交換しても損しないので、この割当で最適。MEX を $k$ に固定するときは、元から $k$ の全個体をさらに 1 回ずつ増やせばよい。

要素数 $N$ に対し時間・追加空間とも $O(N)$。
