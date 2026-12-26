---
title: 同じ値を一斉に消したあとの非空区間和を最大化する
documentation_of: ../../daily/algorithm/EraseValueMaxSubarray.hpp
---

整数列からある一つの値の全出現を消すか、何も消さない。残った空でない列の中で連続区間和の最大値を求める。

## API

`eez::daily::erase_value_max_subarray(a)`

最大和 `sum` と、消した値 `erased`。入力が空なら `nullopt`。 全削除は不可。`erased` が `nullopt` なら削除は不要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EraseValueMaxSubarray.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=erase_value_max_subarray({-3,2,-2,-1,3,-2,3});
    assert(x && x->sum==7 && x->erased==-2);
}
~~~

## 成立する理由

区間総和・最大接頭辞・最大接尾辞・最大区間和の組を連結する木を用いる。一種類ずつ全出現を空要素にして答えを読み、元に戻す。削除は0の挿入ではないので空の組を明示する。非負な値を消しても元列の最大区間和は超えないため、負の種類だけを試す。全種類を通じて削除・復元位置数は各 $N$ 以下。

**関連問題：** [LC3410](https://leetcode.com/problems/maximize-subarray-sum-after-removing-all-occurrences-of-one-element/)
