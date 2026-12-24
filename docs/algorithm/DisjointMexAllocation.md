---
title: 複数の袋に分配して MEX の総和を最大にする
documentation_of: ../../daily/algorithm/DisjointMexAllocation.hpp
---

非負整数を自由に $K$ 袋へ分配する。各袋の最小の欠けた非負整数を MEX とする。 MEX の総和の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_group_mex_sum(values,k)`。空袋・余りを許し、$K=0$ なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DisjointMexAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_group_mex_sum(A{0,0,1,2,2},2)==4);
}
~~~

## 正当性と計算量

MEX が $j+1$ 以上の袋は $0$ から $j$ を各 1 個持つ。個数の上限は $K$ とその全範囲の頻度の最小値。各整数のコピーを常に先頭から順に袋に入れると、これらの上限を同時に達成できる。各しきい値での袋数を足すことで MEX 総和になる。

要素数 $N$ に対して時間・追加空間とも $O(N)$。
