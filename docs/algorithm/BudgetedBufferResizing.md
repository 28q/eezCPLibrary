---
title: 容量の変更回数を制限して余るバッファを最小化する
documentation_of: ../../daily/algorithm/BudgetedBufferResizing.hpp
---

各時刻の必要容量 P が与えられる。容量が不足しないよう、初期設定後 K 回まで変更し、各時刻の余剰容量の総和を最小にする。 最小余剰と、設定容量ごとの半開区間。

## API

`eez::daily::budgeted_buffer_resizing(p,k,limit)`

必要容量・K は非負。既定 N≤600、最大 2000。超過は std::length_error、不正値は std::nullopt。連続する同容量区間は実際の変更を要しない。

**計算量：** 使用区間数 $G=\min(N,K+1)$ として $O(GN^2)$ 時間、$O(GN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BudgetedBufferResizing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{10,20,15};
    auto a=budgeted_buffer_resizing(p,1);
    assert(a && a->waste==5 && a->runs.size()==2);
}
~~~

## 成立する理由

同一容量で使う区間の最適値はその区間最大。一区間の余剰は最大値と長さの積から区間和を引いた値である。区間数と右端の DP で最後の左端を探索する。分割を追加しても余剰は増えないので、要求数以下で使える最大区間数ちょうどを使ってよい。
