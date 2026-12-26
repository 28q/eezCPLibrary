---
title: 区間の中から高々 K 点を取り除いて残る和を最大化する
documentation_of: ../../daily/algorithm/PuncturedMaximumSubarray.hpp
---

整数列の非空区間を選び、その中の高々 $K$ 点を削除する。少なくとも一要素を残すとき、最大の残存和と実現方法を求める。

## API

`eez::daily::punctured_maximum_subarray(a,k)`

最大和、元の区間、削除した添字列。空の入力では `nullopt`。 $K$ は非負。全要素が負でも空列にはしない。同点なら少ない削除手数を優先する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(K'+1))$ 時間、$O(K'+1)$ 作業空間。$K'=\min(K,N-1)$。

## 使用例

~~~cpp
#include "daily/algorithm/PuncturedMaximumSubarray.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=punctured_maximum_subarray({1,-2,0,3},1); assert(p && p->sum==4 && p->erased==std::vector<int>{1});
}
~~~

## 成立する理由

現在位置まで続く選択を、すでに削除した数別に管理する。次の値を残す・捨てる・新たに開始する以外の遷移はない。最適区間が決まれば、その区間で最も小さい指定個数を削ることが最適である。

**関連問題：** [LC1186](https://leetcode.com/problems/maximum-subarray-sum-with-one-deletion/)
