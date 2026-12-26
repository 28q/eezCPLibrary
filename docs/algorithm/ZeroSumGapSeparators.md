---
title: 符号付き列に最少の区切り値を挿入し零和区間をなくす
documentation_of: ../../daily/algorithm/ZeroSumGapSeparators.hpp
---

隣接する要素の間に整数を挿入できる。和が零となる非空区間が一つも残らないようにする最少の挿入位置と値を求める。

## API

`eez::daily::zero_sum_gap_separators(a)`

挿入する各元添字の直前と全てに共用できる値。元列に零があると nullopt。 入力は任意の int、挿入値は int64_t。空列も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ZeroSumGapSeparators.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=zero_sum_gap_separators({1,-1,1}); assert(p && p->before.size()==2);
}
~~~

## 成立する理由

区切られた各ブロックの内部に零和区間がなければよい。累積和が初めて重複した位置の直前で区切ると、必要な区切りを最も右に置ける。元列の絶対値総和より大きい正の値を挿せば、区切りをまたぐ区間の和は正になる。

**関連問題：** [CF1426D](https://codeforces.com/contest/1426/problem/D)
