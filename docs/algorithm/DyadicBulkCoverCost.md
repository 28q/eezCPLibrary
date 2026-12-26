---
title: 二冪容量の容器を必要量以上になるまで購入する
documentation_of: ../../daily/algorithm/DyadicBulkCoverCost.hpp
---

種類 $i$ の容器には $2^i$ 単位入り、価格 $c_i$ で個数制限なく買える。余分に買ってもよい。 指定量以上を購入する最小費用を求める。

## API

`minimum_dyadic_cover_cost(prices, need)` は `optional<uint64_t>`。種類数 0 なら目標 0 にのみ 0 を返す。価格と目標は32ビット非負整数、種類数は最大32（超過は `length_error`）。

~~~cpp
#include "daily/algorithm/DyadicBulkCoverCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> prices{5,7,8};
    assert(minimum_dyadic_cover_cost(prices,3)==8);
}
~~~

## 正当性と計算量

$c_i$ を $\min(c_i,2c_{i-1})$ に前処理すると、下位を 2 個使うより 1 つ上の単位が高くならない。従って大きい単位から必要量を超えない最大個数まで確定できる。ただし超過購入して最適にする案もあり、残りをこの単位 1 個で覆って終了する価格を各桁で比較する。

種類数 $D$ に対して時間・追加空間とも $O(D)$。
